/* Independent O(N^2) check: Akiyama-Tanigawa table mod q = p^e (as in the A403966 paper),
   prints n, a(n) mod q for n = 0..N, with B_1 = -1/2 (A403965); sign = +1 gives A403966.
   usage: at_check p e N [sign] */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint64_t u64; typedef unsigned __int128 u128; typedef __int128 i128;
static u64 inv(u64 a,u64 m){i128 t=0,nt=1,r=m,nr=a%m;while(nr){i128 q=r/nr,x;x=t-q*nt;t=nt;nt=x;x=r-q*nr;r=nr;nr=x;}if(r!=1){fprintf(stderr,"noinv\n");exit(1);}return (u64)(t<0?t+m:t);}
int isprime(u64 k){if(k<2)return 0;for(u64 d=2;d*d<=k;d++)if(k%d==0)return 0;return 1;}
int main(int c,char**v){u64 p=atoll(v[1]);int e=atoi(v[2]);u64 N=atoll(v[3]);int sg=c>4?atoi(v[4]):-1;
 u64 q=1;for(int i=0;i<e;i++)q*=p;
 u64 *w=malloc(sizeof(u64)*(N+2)),P=1,S=0;
 for(u64 n=0;n<=N;n++){
   u64 Pn=(n>=2&&isprime(n))?(u64)((u128)P*n%q):P;
   printf("%llu %llu\n",(unsigned long long)n,(unsigned long long)((u128)Pn*S%q));
   if(n==N)break;
   P=Pn; u64 k=n;                       /* add k# * B_k */
   w[k]=inv(k+1,q);
   for(u64 j=k;j>=1;j--){u64 d=(w[j-1]+q-w[j])%q; w[j-1]=(u64)((u128)j*d%q);}
   u64 Bk=w[0];                         /* AT gives B_k(1): B_1=+1/2 */
   if(k==1&&sg<0) Bk=q-Bk;              /* B_1(0) = -1/2 */
   S=(S+(u128)P*Bk)%q;
 }
 return 0;}
