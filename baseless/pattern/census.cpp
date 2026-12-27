// A third computation, independent of both search traversals.
// Count eligible nonempty *multisets* exactly, without testing their orders.
#include <cstdint>
#include <cstdio>
#include <algorithm>
#include <cassert>
using I=uint64_t;
using W=unsigned __int128;
constexpr I U=I(1)<<58, maxn=6000000;
I data[2][maxn];
int n[2]={}, group[38]={};
void half(int g,int cap,I r){
    assert(n[g]<int(maxn));
    data[g][n[g]++]=r;
    for(int x=cap;x>=2;x--)if(group[x]==g){
        I l=r*x/38;
        if(l+38<=U/38) break;
        half(g,x,l);
    }
}
I count(I e){
    int j=n[1]; I sum=0;
    for(int i=0;i<n[0];++i){
        while(j>0 && W(38)*(data[0][i]+e)*(data[1][j-1]+e)>W(U)*U)--j;
        sum+=n[1]-j;
    }
    return sum-1; // omit the empty tail
}
int main(){
    for(int x:{37,34,32,30,28,27,24,22,21,18,17,14,12,11,8,6,5,3,2})group[x]=1;
    for(int g:{0,1}){
        half(g,37,U);
        std::sort(data[g],data[g]+n[g]);
    }
    I lo=count(0),hi=count(38);
    // At least five ambiguous pairs: k copies of 19 plus 2^k, k=1..5.
    // Product 38^k, length k+1, so each has exactly R=1/38.
    assert(hi==lo+5);
    printf("half sizes %d %d; strict %llu; with boundary %llu\n",n[0],n[1],
        (unsigned long long)lo,(unsigned long long)hi);
}
