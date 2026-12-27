#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static unsigned long long rngs; static unsigned rnd(){rngs^=rngs<<13;rngs^=rngs>>7;rngs^=rngs<<17;return rngs>>32;}
#define NMAX 3500
#define AMAX 2000
#define KMAX 24
int isprime[NMAX+1],primes[1200],np=0,K;
int cnt[NMAX+1]; double wgt[NMAX+1];
void add(int a,int d){for(int j=0;j<np;j++){int n=a+primes[j];if(n>NMAX)break;cnt[n]+=d;}}
int first_unc(){for(int n=2;n<=NMAX;n++)if(!cnt[n])return n;return NMAX+1;}
double wcost(){double c=0;for(int n=2;n<=NMAX;n++)if(!cnt[n])c+=wgt[n];return c;}
void rebuild(int*a){memset(cnt,0,sizeof cnt);for(int i=0;i<K;i++)add(a[i],1);}
void hill(int*a){
 rebuild(a);
 for(int round=0;round<100;round++){
  int bf=first_unc(); double bc=wcost(); int bi=-1,ba=-1;
  for(int i=0;i<K;i++){ add(a[i],-1);
   for(int nw=0;nw<=AMAX;nw++){int dup=0;for(int t=0;t<K;t++)if(t!=i&&a[t]==nw)dup=1;if(dup)continue;
    add(nw,1);int f=first_unc();double c=wcost();add(nw,-1);
    if(f>bf||(f==bf&&c<bc-1e-12)){bf=f;bc=c;bi=i;ba=nw;}}
   add(a[i],1);}
  if(bi<0)break; a[bi]=ba; rebuild(a);
 }
}
int main(int argc,char**argv){
 K=atoi(argv[1]); int iters=atoi(argv[2]); rngs=strtoull(argv[3],0,10)|1; double scale=atof(argv[4]);
 for(int i=2;i<=NMAX;i++)isprime[i]=1;
 for(int i=2;i*i<=NMAX;i++)if(isprime[i])for(int j=i*i;j<=NMAX;j+=i)isprime[j]=0;
 for(int i=2;i<=NMAX;i++)if(isprime[i])primes[np++]=i;
 for(int n=2;n<=NMAX;n++)wgt[n]=exp(-(n-2)/scale)+0.00005;
 int best[KMAX],cur[KMAX];
 for(int i=0;i<K;i++)best[i]=atoi(argv[5+i]);
 hill(best); rebuild(best); int bf=first_unc(); double bc=wcost();
 printf("init hill k=%d first %d wcost %.5f shifts:",K,bf,bc);for(int i=0;i<K;i++)printf(" %d",best[i]);printf("\n");fflush(stdout);
 for(int it=0;it<iters;it++){
  memcpy(cur,best,sizeof cur);
  int r=1+rnd()%3;
  for(int s=0;s<r;s++){int idx=rnd()%K; int nw;
    if(rnd()%2) nw=cur[idx]+(int)(rnd()%601)-300; else nw=rnd()%1800;
    if(nw<0)nw=0; int dup=0;for(int t=0;t<K;t++)if(t!=idx&&cur[t]==nw)dup=1; if(!dup)cur[idx]=nw;}
  hill(cur); rebuild(cur); int f=first_unc(); double c=wcost();
  if(f>bf||(f==bf&&c<bc-1e-12)){bf=f;bc=c;memcpy(best,cur,sizeof cur);
   printf("it %d IMPROVE first %d wcost %.5f shifts:",it,bf,bc);for(int i=0;i<K;i++)printf(" %d",best[i]);printf("\n");fflush(stdout);}
  if(it%20==19)printf("it %d best first %d wcost %.5f\n",it,bf,bc),fflush(stdout);
 }
 printf("BEST k=%d first %d wcost %.5f shifts:",K,bf,bc);for(int i=0;i<K;i++)printf(" %d",best[i]);printf("\n");
 return 0;
}
