// Exhaustive baseless search by unordered tail, b=4..64. See README.md.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <algorithm>
#include <ctime>
#include <bit>
using I=int64_t; using M=uint64_t;
constexpr int SHIFT=50;
constexpr I U=I(1)<<SHIFT, E=32768;
M possible[256][256];
int b,c,freq[64],path[384];
I digit[64],cap,ceil_div[64];
unsigned long long sets=0,steps=0,slow=0,hits=0;

// Little endian limbs, only for deep states.
struct Big {
    // All limbs, including spare ones, are initialized before copying.
    uint32_t d[96]{}; int n;
    Big(unsigned x=0):n(1){d[0]=x;}
    void muladd(unsigned k,unsigned a=0) {
        M r=a;
        for(int i=0;i<n;++i){ r+=M(d[i])*k;d[i]=uint32_t(r);r>>=32; }
        if(r){ assert(n<96);d[n++]=uint32_t(r); }
    }
    int cmp(const Big& y) const {
        if(n!=y.n)return n-y.n;
        for(int i=n;i--;)if(d[i]!=y.d[i])return d[i]<y.d[i]?-1:1;
        return 0;
    }
};
void emit(int p){
    ++hits;printf("digits");for(int i=0;i<p;i++)printf(" %d",path[i]);puts("");
}
// Recover the prefix from the digits. Compare V*b^m with F*P and (F+c)*P.
void exact(int p,int m,M mask){
    ++slow;
    Big A,B;
    for(int i=0;i<p;++i){ unsigned x=path[i];A.muladd(b,x);B.muladd(x,x*x); }
    if(!m){ if(A.cmp(B)==0)emit(p);return; }
    for(int i=0;i<m;i++)A.muladd(b);
    Big C=B;
    C.muladd(1,c);
    for(M w=mask;w;w&=w-1){
        int x=std::countr_zero(w);
        for(int j=0;j<freq[x];j++){ B.muladd(x);C.muladd(x); }
    }
    if(A.cmp(B)<=0||A.cmp(C)>=0)return;
    for(M w=mask;w;w&=w-1){
        int x=std::countr_zero(w);path[p]=x;
        exact(p+1,m-1,--freq[x]?mask:mask^(M(1)<<x));++freq[x];
    }
}
// q <= U*Q <= q+E, h <= U*H <= h+err
void walk(int p,int m,M mask,I q,I h,I err){
    ++steps;
    // See METHOD.md for the directed rounding bounds.
    assert(0<=q && q<b*U && -U/64<=h && h<=cap && 0<=err && err<=U/64);
    // Each index l covers true scaled values in [l/4,(l+2)/4].
    M allowed=possible[q>>(SHIFT-2)][std::max(I(0),h)>>(SHIFT-2)];
    for(M w=mask&allowed;w;w&=w-1){
        int x=std::countr_zero(w);
        I r=q*x/b;
        I t=(h-digit[x]+r)*x;
        I e=(err+E)*x;
        if(t+e<0 || t>(m==1?0:cap))continue;
        path[p]=x;
        M left=--freq[x]?mask:mask^(M(1)<<x);
        if(m==1 || e>U/64)exact(p+1,m-1,left);
        else walk(p+1,m-1,left,r,t,e);
        ++freq[x];
    }
}
inline void solve(int m,M mask,I q,int mn){
    // For next digit x, H=x*(1-Q/b)+H'/x, with 0<=H'<c.
    I lo=mn*(U-(q+E)/b-1);
    I hi=std::min(cap,c*(U-q/b)+ceil_div[mn]);
    int top=int((q+E)>>SHIFT);
    int a=std::min(top,c);
    for(;a>=1;--a){
        I h=(q-digit[a])*a;
        if(h>hi){
            // smaller root < q/U-a by symmetry
            a=std::min(a-1,top-a);
            break;
        }
        if(h+a*E>=lo){path[0]=a;walk(1,m,mask,q,h,a*E);}
    }
    for(;a>=1;--a){
        I h=(q-digit[a])*a;
        if(h<=hi && h+a*E>=lo){path[0]=a;walk(1,m,mask,q,h,a*E);}
    }
}
// Tail digits in nonincreasing order. Every nonempty node is a possible tail.
void gen(int m,M mask,I q,int mn){
    ++sets;
    assert(m<320);
    if(m)solve(m,mask,q,mn);
    for(int x=mn;x>=2 && q<digit[x];--x){
        ++freq[x];
        gen(m+1,mask|(M(1)<<x),q*b/x,x);
        --freq[x];
    }
}
int main(int argc,char**argv){
    if(argc!=2 || (b=atoi(argv[1]))<4 || b>64)return 2;
    c=b-1;cap=c*U;
    for(int x=1;x<=c;++x){digit[x]=x*U;ceil_div[x]=(cap+x-1)/x;}
    for(int i=0;i<4*b;i++)for(int j=0;j<4*b;j++)for(int x=2;x<b;x++)
        if((j+2)*b >= x*(4*b-i-2) && j*b*x <= x*x*(4*b-i)+4*c*b)
            possible[i][j]|=M(1)<<x;
    gen(0,0,U,c);
    printf("done b=%d hits=%llu sets=%llu walks=%llu exact=%llu cpu=%.3f\n",b,hits,sets,steps,slow,double(clock())/CLOCKS_PER_SEC);
}
