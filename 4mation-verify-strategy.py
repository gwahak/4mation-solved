import json
from functools import lru_cache
S=json.load(open('4mation-winning-strategy.json'))
N=7
adj=[[j for j in range(49) if max(abs(i//7-j//7),abs(i%7-j%7))==1] for i in range(49)]
lines=[]
for r in range(7):
 for c in range(7):
  for dr,dc in [(0,1),(1,0),(1,1),(1,-1)]:
   if 0<=r+3*dr<7 and 0<=c+3*dc<7:lines.append(tuple((r+k*dr)*7+c+k*dc for k in range(4)))
at=[[w for w in lines if i in w] for i in range(49)]
def won(b,i,p):return any(all(b[j]==p for j in w) for w in at[i])
def legal(b,l,p):
 if b.count(p)>=24:return []
 m=[j for j in adj[l] if b[j]==0]
 return m or [j for j in range(49) if b[j]==0 and any(b[k]==3-p for k in adj[j])]
def key(b,l):
 a=sum(1<<(i//7*8+i%7) for i,v in enumerate(b) if v==1); z=sum(1<<(i//7*8+i%7) for i,v in enumerate(b) if v==2)
 return f'{a:x}:{z:x}:{l//7*8+l%7}'
used=set()
@lru_cache(None)
def verify(b,l,p):
 assert not won(b,l,3-p), (b,l,p)
 m=legal(b,l,p);assert m
 if p==1:
  for i in m:
   q=b[:i]+(1,)+b[i+1:]
   if won(q,i,1):return 1
  k=key(b,l);used.add(k);v=S[k];i=v//8*7+v%8;assert i in m
  q=b[:i]+(1,)+b[i+1:]
  return 1+verify(q,i,2)
 else:
  return 1+max(verify(b[:i]+(2,)+b[i+1:],i,1) for i in m)
for i in [17,16]:
 b=[0]*49;b[24]=1;b[i]=2
 print('reply',i,'max total plies',2+verify(tuple(b),i,1),'cache',verify.cache_info(),flush=True)
print('strategy entries',len(S),'used',len(used))
