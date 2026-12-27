// Search for "stuck" primes p<=X: p=5 mod 6 prime, S_p=p^2+p+1 composite, and every prime
// factor of S_p lies in W = { S_r prime : r prime, r in {2,3} or r = 2 mod 3 }.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef unsigned __int128 u128; typedef uint64_t u64;
static u64 mulmod(u64 a,u64 b,u64 m){return (u128)a*b%m;}
static u64 powmod(u64 a,u64 e,u64 m){u64 r=1;a%=m;while(e){if(e&1)r=mulmod(r,a,m);a=mulmod(a,a,m);e>>=1;}return r;}
static int isprime(u64 n){ if(n<2)return 0; static const u64 sp[]={2,3,5,7,11,13,17,19,23,29,31,37};
 for(int i=0;i<12;i++){if(n%sp[i]==0)return n==sp[i];}
 u64 d=n-1;int s=0;while(!(d&1)){d>>=1;s++;}
 for(int i=0;i<12;i++){u64 x=powmod(sp[i],d,n); if(x==1||x==n-1)continue; int ok=0; for(int j=1;j<s;j++){x=mulmod(x,x,n); if(x==n-1){ok=1;break;}} if(!ok)return 0;}
 return 1;}
int main(int argc,char**argv){ u64 X=strtoull(argv[1],0,10);
 unsigned char *comp=calloc(X+1,1); for(u64 i=2;i*i<=X;i++) if(!comp[i]) for(u64 j=i*i;j<=X;j+=i) comp[j]=1;
 u64 L=X/6+1; u64 *cof=calloc(L,8);
 for(u64 n=5;n<=X;n+=6) if(!comp[n]) cof[(n-5)/6]=n*n+n+1;
 u64 nw=0;
 for(u64 r=2;r<=X;r++){ if(comp[r]) continue; if(r>3 && r%3!=2) continue; u64 w=r*r+r+1; if(!isprime(w)) continue; nw++;
   if(w>(u64)X*X) break;
   u64 roots[2]={r%w,(w-1-r)%w};
   for(int k=0;k<2;k++){ u64 n0=roots[k]; // n = n0 + t*w, need n = 5 mod 6
     u64 t; for(t=0;t<6;t++) if((n0+t*w)%6==5) break; if(t==6) continue;
     for(u64 n=n0+t*w;n<=X;n+=6*w){ u64 *c=&cof[(n-5)/6]; if(!*c) continue; while(*c%w==0 && *c>1) *c/=w; }
   }}
 u64 cnt=0;
 for(u64 n=5;n<=X;n+=6) if(!comp[n] && cof[(n-5)/6]==1){ u64 S=n*n+n+1; if(!isprime(S)){ printf("STUCK p=%llu S=%llu\n",(unsigned long long)n,(unsigned long long)S); cnt++; } }
 fprintf(stderr,"X=%llu |W used|=%llu stuck=%llu\n",(unsigned long long)X,(unsigned long long)nw,(unsigned long long)cnt);
 return 0;}
