import sys

data = sys.stdin.read().split()
t = int(data[0])
idx = 1
for _ in range(t):
    a = int(data[idx])
    b = int(data[idx + 1])
    idx += 2
    if b.bit_length() > a.bit_length():
        print(-1)
