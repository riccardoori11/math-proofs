// Look for TWO witnesses in each base using three-digit suffix joins.
// This is an existence scan, not a way to certify uniqueness.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <vector>
#include <cassert>
#include <ctime>
using I=int64_t;
struct Tail{int p,d,v; bool operator<(const Tail& y)const{return p<y.p || (p==y.p&&d<y.d);}};
int b,c,B;
std::vector<Tail> tails;
std::vector<int> nextidx;
std::vector<I> hits;
void init(){
    B=b*b*b;
    for(int x=2;x<b;x++)for(int y=2;y<b;y++)for(int z=b*b/(x*y)+1;z<b;z++){
        int v=(x*b+y)*b+z,d=(((x*x+y)*y)+z)*z-v;
        assert(d>0);
        tails.push_back({x*y*z,d,v});
    }
    std::sort(tails.begin(),tails.end());
    nextidx.resize(B+2);
    int j=0;
    for(int p=0;p<=B+1;p++){
        while(j<int(tails.size())&&tails[j].p<p)++j;
        nextidx[p]=j;
    }
}
void search(int m,I v,I f){
    if(hits.size()>=2)return;
    if(m){
        for(int x=(v?2:1);x<b&&hits.size()<2;++x){
            I w=b*v+x,g=(f+x)*x;
            if(w<g+c) search(m-1,w,g);
        }
        return;
    }
    I a=v*B;
    I lo=a/(f+c)+1, hi=std::min<I>(B,(a-1)/f);
    if(lo>hi)return;
    int j=nextidx[lo],end=nextidx[hi+1];
    while(j<end && hits.size()<2){
        int p=tails[j].p;
        I d=a-f*p;
        int k=nextidx[p+1];
        if(d<=tails[k-1].d && d>=tails[j].d){
            int pos=std::lower_bound(tails.begin()+j,tails.begin()+k,Tail{p,int(d),0})-tails.begin();
            for(;pos<k && tails[pos].d==d && hits.size()<2;pos++)hits.push_back(a+tails[pos].v);
        }
        j=k;
    }
}
int main(int argc,char**argv){
    if(argc!=3)return 2;
    b=atoi(argv[1]);int maxlen=atoi(argv[2]);
    if(b<4||b>150||maxlen<2||maxlen>9||(b>125&&maxlen>8))return 2;
    c=b-1;
    for(int a=1;a<b;a++)for(int x=2;x<b;x++){
        int v=a*b+x,f=(a*a+x)*x;
        if(v==f)hits.push_back(v);
        if(maxlen>=3)for(int y=2;y<b;y++)if(v*b+y==(f+y)*y)hits.push_back(v*b+y);
    }
    if(hits.size()<2&&maxlen>=4){
        init();
        for(int i=1;i<=maxlen-3&&hits.size()<2;i++)search(i,0,0);
    }
    std::sort(hits.begin(),hits.end());
    printf("%d",b);
    for(I n:hits)printf(" %lld",(long long)n);
    puts("");
}
