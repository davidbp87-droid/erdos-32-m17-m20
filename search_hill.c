#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define NMAX 6000
#define AMAX 2500
#define KMAX 24
int isprime[NMAX+1],primes[1000],np=0,K;
int cnt[NMAX+1]; double wgt[NMAX+1];
void add(int a,int d){for(int j=0;j<np;j++){int n=a+primes[j];if(n>NMAX)break;cnt[n]+=d;}}
int first_unc(){for(int n=2;n<=NMAX;n++)if(!cnt[n])return n;return NMAX+1;}
double wcost(){double c=0;for(int n=2;n<=NMAX;n++)if(!cnt[n])c+=wgt[n];return c;}
int main(int argc,char**argv){
 K=argc-1; int a[KMAX];
 for(int i=2;i<=NMAX;i++)isprime[i]=1;
 for(int i=2;i*i<=NMAX;i++)if(isprime[i])for(int j=i*i;j<=NMAX;j+=i)isprime[j]=0;
 for(int i=2;i<=NMAX;i++)if(isprime[i])primes[np++]=i;
 for(int n=2;n<=NMAX;n++)wgt[n]=exp(-(n-2)/300.0)+0.0001;
 for(int i=0;i<K;i++){a[i]=atoi(argv[1+i]);add(a[i],1);}
 printf("start k=%d first %d wcost %.5f\n",K,first_unc(),wcost());fflush(stdout);
 for(int round=0;round<200;round++){
  int bf=first_unc(); double bc=wcost(); int bi=-1,ba=-1;
  // try additions if K<KMAX handled outside; here swaps and also pure add evaluated as bi=-2
  for(int i=0;i<K;i++){
   add(a[i],-1);
   for(int nw=0;nw<=AMAX;nw++){
    int dup=0;for(int t=0;t<K;t++)if(t!=i&&a[t]==nw)dup=1; if(dup)continue;
    add(nw,1); int f=first_unc(); double c=wcost(); add(nw,-1);
    if(f>bf||(f==bf&&c<bc-1e-12)){bf=f;bc=c;bi=i;ba=nw;}
   }
   add(a[i],1);
  }
  if(bi<0){printf("local opt round %d first %d wcost %.5f\n",round,bf,bc);break;}
  add(a[bi],-1); a[bi]=ba; add(ba,1);
  printf("round %d swap idx%d->%d first %d wcost %.5f shifts:",round,bi,ba,bf,bc);
  for(int i=0;i<K;i++)printf(" %d",a[i]); printf("\n");fflush(stdout);
 }
 printf("FINAL k=%d first %d shifts:",K,first_unc());for(int i=0;i<K;i++)printf(" %d",a[i]);printf("\n");
 // best single addition
 int bf=0,ba=-1;double bc=1e9;
 for(int nw=0;nw<=AMAX;nw++){int dup=0;for(int t=0;t<K;t++)if(a[t]==nw)dup=1;if(dup)continue;add(nw,1);int f=first_unc();double c=wcost();add(nw,-1);if(f>bf||(f==bf&&c<bc)){bf=f;bc=c;ba=nw;}}
 printf("BESTADD a=%d first %d wcost %.5f\n",ba,bf,bc);
 return 0;
}
