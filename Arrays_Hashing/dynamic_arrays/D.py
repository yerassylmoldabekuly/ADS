m=int(input().split()[0])
g={complex(i,j):v for i in range(m)for j,v in enumerate(input().split())}
q=[k for k in g if g[k]=='2'];t=0
while q:q=[p for k in q for p in(k+1,k-1,k+1j,k-1j)if g.get(p)=='1'and not g.update({p:'2'})];t+=bool(q)
print(-1 if'1'in g.values()else t)