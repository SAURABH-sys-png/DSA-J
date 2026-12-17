import sys


def solve(n, k, a):
    ops = []
    nxt = None  # None = no upper bound yet (last element)
    for i in range(n - 1, -1, -1):
        x = a[i]
        best = None
        # '*' is listed first, so it wins ties
        for ch, v in (("*", x * k), ("+", x + k), ("-", x)):
            if (nxt is None or v <= nxt) and (best is None or v > best[1]):
                best = (ch, v)
        if best is None:  # nothing fits -> impossible
            return "-1"
        ops.append(best[0])
        nxt = best[1]  # final value of this position
    return "".join(reversed(ops))


def main():
    data = sys.stdin.buffer.read().split()
    idx = 0
    t = int(data[idx])
    idx += 1
    out = []
    for _ in range(t):
        n = int(data[idx])
        k = int(data[idx + 1])
        idx += 2
        a = [int(x) for x in data[idx : idx + n]]
        idx += n
        out.append(solve(n, k, a))
    print("\n".join(out))


if __name__ == "__main__":
    main()
