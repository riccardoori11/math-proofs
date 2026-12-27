/* Independent check of B_k mod p^2 (even k, 2<=k<=p-3) via  sum_{j=1}^{p-1} j^k == p*B_k (mod p^3). */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned __int128 u128; typedef uint64_t u64;
static u64 pw(u64 a,u64 e,u64 m){u64 r=1%m;a%=m;while(e){if(e&1)r=(u128)r*a%m;a=(u128)a*a%m;e>>=1;}return r;}
int main(int c,char**v){u64 p=atoll(v[1]),m3=p*p*p;
 for(int i=2;i<c;i++){u64 k=atoll(v[i]),s=0;for(u64 j=1;j<p;j++){s+=pw(j,k,m3);if(s>=m3)s-=m3;}
  if(s%p){printf("%llu ERR\n",(unsigned long long)k);continue;} printf("%llu %llu\n",(unsigned long long)k,(unsigned long long)(s/p));}
 return 0;}
