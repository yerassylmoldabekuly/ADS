s,=open(0).read().split()
print(next(p for p in range(1, len(s)+1)if s.startswith(s[p:])))