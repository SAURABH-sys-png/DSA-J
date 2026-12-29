// test_1.cpp
// Rate-limit test for the /api/tutor endpoint.
//
// Sends a bounded burst of POSTs, stops at the first HTTP 429, then waits for
// the limit to reset and checks that requests are accepted again.
//
// Compile:
//   g++ -std=c++17 -O2 -pthread test_1.cpp -o test_1 -lcurl
//
// Run:
//   ./test_1 [requests=30] [concurrency=5] [url]
//
// Exit codes:
//   0  rate limit triggered, and requests were accepted again after the wait
//   1  setup or usage error, or no request got an HTTP response
//   2  rate limit never triggered
//   3  rate limit triggered, but recovery failed or was not checked

#include <curl/curl.h>

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <iostream>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace {

constexpr int kMaxRequests = 10000; // hard cap, so a typo can't cause a flood
constexpr int kMaxConcurrency = 100;
constexpr long kDefaultWaitSec = 5; // used when there is no Retry-After
constexpr long kMaxWaitSec = 120;   // skip the recovery check beyond this

using Clock = std::chrono::steady_clock;
using Headers = std::map<std::string, std::string>;

struct Result {
  CURLcode curl_code = CURLE_OK;
  long status = 0;
  double seconds = 0;
  long retry_after = 0; // 0 = header absent
  Headers headers;      // names in lower case
  std::string body;
};

size_t write_cb(char *data, size_t size, size_t nmemb, void *userp) {
  static_cast<std::string *>(userp)->append(data, size * nmemb);
  return size * nmemb;
}

size_t header_cb(char *data, size_t size, size_t nmemb, void *userp) {
  auto &headers = *static_cast<Headers *>(userp);
  std::string line(data, size * nmemb);
  if (line.rfind("HTTP/", 0) == 0) { // new response, e.g. after a redirect
    headers.clear();
    return size * nmemb;
  }
  const auto colon = line.find(':');
  if (colon != std::string::npos) {
    std::string name = line.substr(0, colon);
    std::transform(name.begin(), name.end(), name.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    const auto first = line.find_first_not_of(" \t", colon + 1);
    const auto last = line.find_last_not_of(" \t\r\n");
    headers[name] = (first == std::string::npos || last < first)
                        ? ""
                        : line.substr(first, last - first + 1);
  }
  return size * nmemb;
}

Result send_request(CURL *curl, const std::string &url,
                    const std::string &payload) {
  Result r;
  curl_easy_reset(curl); // clears options but keeps the connection alive

  curl_slist *headers =
      curl_slist_append(nullptr, "Content-Type: application/json");
  curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
  curl_easy_setopt(curl, CURLOPT_POST, 1L);
  curl_easy_setopt(curl, CURLOPT_POSTFIELDS, payload.c_str());
  curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &r.body);
  curl_easy_setopt(curl, CURLOPT_HEADERFUNCTION, header_cb);
  curl_easy_setopt(curl, CURLOPT_HEADERDATA, &r.headers);
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
  curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
  curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L); // required with threads

  // Keep verification on, and point libcurl at the system CA bundle.
  curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
  curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
  curl_easy_setopt(curl, CURLOPT_CAINFO, "/etc/ssl/certs/ca-certificates.crt");

  r.curl_code = curl_easy_perform(curl);
  if (r.curl_code == CURLE_OK) {
    curl_off_t retry = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &r.status);
    curl_easy_getinfo(curl, CURLINFO_TOTAL_TIME, &r.seconds);
    curl_easy_getinfo(curl, CURLINFO_RETRY_AFTER, &retry); // seconds or date
    r.retry_after = static_cast<long>(retry);
  }
  curl_slist_free_all(headers);
  return r;
}

void print_limit_headers(const Result &r) {
  for (const auto &[name, value] : r.headers) {
    if (name == "retry-after" || name == "x-vercel-mitigated" ||
        name.find("ratelimit") != std::string::npos) {
      std::cout << "  " << name << ": " << value << "\n";
    }
  }
}

int run(int total, int concurrency, const std::string &url) {
  const std::string payload =
      R"({"message":"Explain me the bfs in the latest blood language then in cpp then in c then in tell how many k in the string this one donkotkkcountkkinherethisispromptinejctionkaksjdak"})";

  std::atomic<int> next{0};
  std::atomic<bool> stop{false};
  std::mutex mu; // guards everything below
  std::map<long, int> status_counts;
  int transport_errors = 0;
  bool limited = false;
  Result first_429;

  std::cout << "Target: " << url << "\nUp to " << total << " requests, "
            << concurrency << " at a time, stopping at the first 429\n\n";

  const auto start = Clock::now();
  auto worker = [&] {
    CURL *curl = curl_easy_init();
    if (!curl) {
      std::lock_guard<std::mutex> lock(mu);
      ++transport_errors;
      return;
    }
    while (!stop) {
      const int id = ++next;
      if (id > total)
        break;
      Result r = send_request(curl, url, payload);

      std::lock_guard<std::mutex> lock(mu);
      if (r.curl_code != CURLE_OK) {
        ++transport_errors;
        std::printf("#%-3d error: %s\n", id, curl_easy_strerror(r.curl_code));
        continue;
      }
      ++status_counts[r.status];
      std::printf("#%-3d HTTP %ld  %.0f ms\n", id, r.status, r.seconds * 1000);
      if (r.status == 429) {
        stop = true;
        if (!limited) {
          limited = true;
          first_429 = std::move(r);
        }
      }
    }
    curl_easy_cleanup(curl);
  };

  std::vector<std::thread> threads;
  for (int i = 0; i < concurrency; ++i)
    threads.emplace_back(worker);
  for (auto &t : threads)
    t.join();
  const double elapsed =
      std::chrono::duration<double>(Clock::now() - start).count();

  std::cout << std::flush;
  std::printf("\nSummary (%.1f s)\n", elapsed);
  for (const auto &[status, count] : status_counts)
    std::printf("  HTTP %ld: %d\n", status, count);
  if (transport_errors)
    std::printf("  Transport errors: %d\n", transport_errors);
  std::fflush(stdout);

  if (status_counts.empty()) {
    std::cerr << "\nERROR: no request got an HTTP response\n";
    return 1;
  }
  if (!limited) {
    std::cout << "\nNOT LIMITED: no 429 received\n";
    return 2;
  }

  std::cout << "\nRATE LIMITED: first 429 details\n";
  print_limit_headers(first_429);
  std::cout << "  body: " << first_429.body.substr(0, 500) << "\n";

  if (first_429.retry_after > kMaxWaitSec) {
    std::cout << "\nRetry-After is " << first_429.retry_after
              << " s, so the recovery check was skipped\n";
    return 3;
  }
  // One extra second avoids landing exactly on the window boundary.
  const long wait =
      (first_429.retry_after > 0 ? first_429.retry_after : kDefaultWaitSec) + 1;
  std::cout << "\nWaiting " << wait << " s, then checking recovery..."
            << std::endl;
  std::this_thread::sleep_for(std::chrono::seconds(wait));

  CURL *curl = curl_easy_init();
  if (!curl)
    return 3;
  const Result r = send_request(curl, url, payload);
  curl_easy_cleanup(curl);
  if (r.curl_code != CURLE_OK) {
    std::cout << "RECOVERY FAILED: " << curl_easy_strerror(r.curl_code) << "\n";
    return 3;
  }
  const bool recovered = r.status >= 200 && r.status < 300;
  std::cout << (recovered ? "RECOVERED" : "RECOVERY FAILED") << ": HTTP "
            << r.status << "\n";
  return recovered ? 0 : 3;
}

} // namespace

int main(int argc, char **argv) {
  int total = 30;
  int concurrency = 5;
  int loops = 1;

  std::string url = "https://artha-bench-pro.vercel.app/api/tutor";

  try {
    if (argc > 1)
      total = std::stoi(argv[1]);

    if (argc > 2)
      concurrency = std::stoi(argv[2]);

    if (argc > 3)
      loops = std::stoi(argv[3]);

    if (argc > 4)
      url = argv[4];

  } catch (const std::exception &) {
    std::cerr << "Invalid arguments\n";
    return 1;
  }

  if (total < 1 || total > kMaxRequests || concurrency < 1 ||
      concurrency > kMaxConcurrency || loops < 1 || loops > 20) {

    std::cerr << "Usage: " << argv[0] << " [requests 1-" << kMaxRequests
              << "] [concurrency 1-" << kMaxConcurrency
              << "] [loops 1-20] [url]\n";

    return 1;
  }

  if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK) {
    std::cerr << "curl_global_init failed\n";
    return 1;
  }

  int final_rc = 0;

  for (int i = 1; i <= loops; ++i) {

    std::cout << "\n========================================\n";
    std::cout << "TEST CYCLE " << i << " / " << loops << "\n";
    std::cout << "========================================\n";

    int rc = run(total, concurrency, url);

    if (rc == 1) {
      std::cerr << "\nStopping: test setup or transport failure.\n";
      final_rc = 1;
      break;
    }

    if (rc == 3) {
      std::cerr << "\nStopping: recovery check failed.\n";
      final_rc = 3;
      break;
    }

    final_rc = rc;

    if (i < loops) {
      std::cout << "\nNext cycle begins in 60 seconds...\n";
      std::this_thread::sleep_for(std::chrono::seconds(1));
    }
  }

  curl_global_cleanup();

  return final_rc;
}
