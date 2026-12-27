import json,sys
data=json.load(open("witness.json"))
N=5000
is_p=[True]*(N+1);is_p[0]=is_p[1]=False
for i in range(2,int(N**.5)+1):
 if is_p[i]:
  for j in range(i*i,N+1,i): is_p[j]=False
primes=[i for i in range(N+1) if is_p[i]]
def first_unc(A):
 cov=set()
 for a in A:
  for p in primes:
   if a+p>N: break
   cov.add(a+p)
 n=2
 while n in cov: n+=1
 return n
ok=True
for w in data["witnesses"]:
 A=w["shifts"]; assert len(A)==w["k"] and len(set(A))==w["k"] and all(a>=0 for a in A)
 f=first_unc(A); print(f"k={w['k']} first_uncovered={f} M>={f-1}")
 ok &= (f==w["first_uncovered"] and f-1==w["M_lower_bound"])
 # negative control: dropping any shift must not increase first uncovered beyond claim... check at least coverage breaks at or before bound for some? report min
 drops=[first_unc([a for a in A if a!=x]) for x in A]
 print("  drop-one first_uncovered min/max:",min(drops),max(drops))
print("PASS" if ok else "FAIL"); sys.exit(0 if ok else 1)
