/*
 * Independent checker, GCC 14+ (-std=c23). Exact prefix arithmetic.
 * Enumerate ascending tail multisets and enclose P/b^m from below.
 * No floating point, no product table, no recursive H approximation.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
typedef uint64_t u64;
typedef unsigned __int128 u128;
typedef unsigned _BitInt(1200) huge;
enum { N=1<<16, SHIFT=54 };
#define ONE (UINT64_C(1)<<SHIFT)
#ifndef BASE
static int b;
#else
enum { b=BASE };
#endif
static int cnt[45],d[200];
static u64 visits,answers,big;
static struct entry {u64 mask; int a;} pair[N][45];
static int size[N];

// Bucket i overlaps [i/N,(i+2)/N]. Test the residual interval
// for every pair (a,x) using the prefix V=ab+x, F=(a^2+x)x.
static void table(void){
    for(int i=N/b-1;i<N;i++)for(int a=1;a<b;a++){
        if((u64)i*a>N || (u64)(i+2)*(a*a+b-1)<(u64)a*N)continue;
        u64 mask=0;
        for(int x=2;x<b;x++){
            u64 f=(a*a+x)*x, v=a*b+x;
            if((u64)i*b<=x*N && f*b*i<=v*x*N && v*x*N<=(f+b-1)*b*(i+2))
                mask|=UINT64_C(1)<<x;
        }
        if(mask)pair[i][size[i]++]=(struct entry){mask,a};
    }
}
static void emit(int k){
    answers++;printf("digits");for(int i=0;i<=k;i++)printf(" %d",d[i]);
    puts("");fflush(stdout);
}
// Given prefix including k tail digits, real remaining product p and
// base power t, check v*t against [f*p,(f+b-1)*p] exactly.
static void finish(int k,huge v,huge f,huge p,huge t){
    if(t==1){ if(v==f)emit(k);return; }
    huge z=v*t;
    if(z<=f*p || z>=(f+b-1)*p)return;
    for(int x=2;x<b;x++)if(cnt[x]){
        cnt[x]--;d[k+1]=x;
        finish(k+1,v*b+x,(f+x)*x,p/x,t/b);
        cnt[x]++;
    }
}
// k digits taken from the multiset. p is their product, t=b^k.
// r/ONE <= initial tail product ratio <= (r+b)/ONE.
static void extend(int k,int left,u64 mask,u64 v,u64 f,u64 p,u64 t,u64 r){
    if(!left){ if(v==f)emit(k);return; }
    u128 z=((u128)v*p)<<SHIFT;
    if(z<=(u128)f*t*r || z>=(u128)(f+b-1)*t*(r+b))return;
    if(k==5){
        ++big;
        huge rem=1,pow=1;
        for(int i=2;i<b;i++)for(int j=0;j<cnt[i];j++){rem*=i;pow*=b;}
        finish(k,v,f,rem,pow);
        return;
    }
    for(u64 w=mask;w;w &= w-1){
        int x=__builtin_ctzll(w);
        cnt[x]--;d[k+1]=x;
        extend(k+1,left-1,cnt[x]?mask:mask^(UINT64_C(1)<<x),
               v*b+x,(f+x)*x,p*x,t*b,r);
        cnt[x]++;
    }
}
// Any size can be the final size. Ascending digit order is only used
// to generate multisets; the test above tries every viable ordering.
static void generate(int m,int least,u64 mask,u64 r){
    assert(m<190);
    if(m){
        visits++;
        int i=r>>(SHIFT-16);
        assert(i<N);
        for(int j=0;j<size[i];j++){
            int a=pair[i][j].a;
            for(u64 w=mask & pair[i][j].mask;w;w&=w-1){
                int x=__builtin_ctzll(w);
                d[0]=a;d[1]=x;cnt[x]--;
                extend(1,m-1,cnt[x]?mask:mask^(UINT64_C(1)<<x),
                       a*b+x,(a*a+x)*x,x,b,r);
                cnt[x]++;
            }
        }
    }
    for(int x=b-1;x>=least;x--){
        u64 u=r*x/b;
        if((u+b)*b<=ONE)break;
        cnt[x]++;
        generate(m+1,x,mask|(UINT64_C(1)<<x),u);
        cnt[x]--;
    }
}
int main(int argc,char **argv){
    if(argc!=2)return 2;
#ifndef BASE
    b=atoi(argv[1]);
#endif
    if(b!=atoi(argv[1]) || b<4 || b>44)return 2;
    table();
    generate(0,2,0,ONE);
    printf("done b=%d hits=%llu sets=%llu deep=%llu\n",b,
        (unsigned long long)answers,(unsigned long long)visits,(unsigned long long)big);
}
