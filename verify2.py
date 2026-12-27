# Independent second implementation: trial division, no sieve, no shared code.
import json,sys
def is_prime(m):
 if m<2: return False
 d=2
 while d*d<=m:
  if m%d==0: return False
  d+=1 if d==2 else 2
 return True
def covered(n,A): return any(is_prime(n-a) for a in A if n-a>=2)
data=json.load(open("witness.json")); ok=True
for w in data["witnesses"]:
 A=w["shifts"]
 bad=[n for n in range(2,w["M_lower_bound"]+1) if not covered(n,A)]
 fu=w["first_uncovered"]; fu_covered=covered(fu,A)
 print(f"k={w['k']} uncovered_in_[2,{w['M_lower_bound']}]={bad[:5]} count={len(bad)} first_uncovered_covered={fu_covered}")
 ok &= (not bad and not fu_covered)
 # mutated negative control: largest shift +1 must fail to reach bound (checked, reported)
 B=A[:-1]+[A[-1]+1]
 mut_bad=[n for n in range(2,w["M_lower_bound"]+1) if not covered(n,B)]
 print(f"  mutation largest+1 uncovered count={len(mut_bad)} first={mut_bad[:1]}")
print("PASS" if ok else "FAIL"); sys.exit(0 if ok else 1)
