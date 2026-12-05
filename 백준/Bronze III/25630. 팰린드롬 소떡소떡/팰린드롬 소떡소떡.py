n = int(input())
s = input()
a, b = s[:n//2], s[n-n//2:]
b = b[::-1]
cnt = 0
for i in range(len(a)):
    if a[i] != b[i]: cnt += 1
print(cnt)