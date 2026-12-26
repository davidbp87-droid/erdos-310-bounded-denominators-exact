/* Exact B_N(alpha) for Erdős problem #310 finite table.
   best[mask] = min reduced denominator of a nonempty submask S of mask
   with sum_{n in S} 1/n in (0,1], computed by SOS DP over masks of [1..N].
   Initial values use exact integer arithmetic over L=lcm(1..N) (int64).
   B_N(alpha) = max over masks A with |A| >= ceil(alpha*N) of best[A]. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
static long long llgcd(long long a,long long b){while(b){long long t=a%b;a=b;b=t;}return a;}
int main(int argc,char**argv){
 if(argc<2){fprintf(stderr,"usage: compute_b N\n");return 1;}
 int N=atoi(argv[1]);
 long long L=1; for(int i=2;i<=N;i++) L=L/llgcd(L,i)*i;
 size_t M=(size_t)1<<N;
 int64_t *num=malloc(M*sizeof(int64_t));
 uint8_t *best=malloc(M);
 if(!num||!best){fprintf(stderr,"oom\n");return 1;}
 num[0]=0; best[0]=255;
 for(size_t mask=1;mask<M;mask++){
   int b=__builtin_ctzll((unsigned long long)mask);
   size_t prev=mask^((size_t)1<<b);
   num[mask]=num[prev]+L/(b+1);
   if(num[mask]<=L){ long long d=L/llgcd(num[mask],L); best[mask]= d>254?254:(uint8_t)d; /* cap: B<<254 in range */ }
   else best[mask]=255;
 }
 free(num);
 for(int i=0;i<N;i++)
   for(size_t mask=0;mask<M;mask++) if(mask>>i&1){
     uint8_t v=best[mask^((size_t)1<<i)]; if(v<best[mask]) best[mask]=v;
   }
 int alphas[3][2]={{1,2},{1,3},{1,4}};
 for(int t=0;t<3;t++){
   int m=(alphas[t][0]*N+alphas[t][1]-1)/alphas[t][1];
   int mx=0; size_t arg=0;
   for(size_t mask=0;mask<M;mask++)
     if(__builtin_popcountll((unsigned long long)mask)>=m && best[mask]>mx){mx=best[mask];arg=mask;}
   printf("%d,%d,%d,%d,%d,",N,alphas[t][0],alphas[t][1],m,mx);
   int first=1;
   for(int i=0;i<N;i++) if(arg>>i&1){printf(first?"%d":" %d",i+1);first=0;}
   printf("\n");
 }
 free(best);
 return 0;
}
