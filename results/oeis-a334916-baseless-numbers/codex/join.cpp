// Fixed-length existence search. Join a short prefix to a distinct tail product.
// All candidates must still pass digit-by-digit equality.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <queue>
#include <cassert>
#include <ctime>
using I=uint64_t;
using Wide=unsigned __int128;
using std::vector;
int b,c,shift,len,goal;
I B=1;
vector<I> products{1};
vector<int> idx;
struct Row {
    I p;
    int x;
    size_t i;
    bool operator<(const Row& a)const{return p>a.p;}
};
void extend(){
    std::priority_queue<Row> heap;
    for(int x=2;x<b;x++){
        size_t i=std::upper_bound(products.begin(),products.end(),B/x)-products.begin();
        if(i<products.size())heap.push({products[i]*x,x,i});
    }
    vector<I> out;
    while(!heap.empty()){
        Row r=heap.top();heap.pop();
        if(out.empty()||out.back()!=r.p)out.push_back(r.p);
        if(++r.i<products.size()){r.p=products[r.i]*r.x;heap.push(r);}
    }
    products.swap(out);B*=b;
    fprintf(stderr,"power=%llu distinct=%zu cpu=%.3f\n",(unsigned long long)B,products.size(),double(clock())/CLOCKS_PER_SEC);
}
bool tail(I P,I power,I D,Wide v){
    if(power==1){
        if(P!=1 || D!=0)return false;
        char buf[64];int i=63;buf[i]=0;
        do{buf[--i]='0'+v%10;v/=10;}while(v);
        printf("%d %s\n",b,buf+i);fflush(stdout);
        return --goal==0;
    }
    I sub=power/b;
    // The residual D decreases by x*(P-sub); nonempty suffixes have D>0.
    I diff=P-sub;
    if(sub==1){
        if(P>=I(b)||D!=P*diff)return false;
        return tail(1,1,0,v*b+P);
    }
    int high=std::min<I>(c,(D-1)/diff);
    for(int x=high;x>=2;x--){
        I d=D-x*diff;
        if(d*x>=I(c)*P) continue;
        if(P%x || P/x>=sub)continue;
        if(tail(P/x,sub,d,v*b+x))return true;
    }
    return false;
}
template<class T> bool prefix(int n,I v,I f){
    if(n){
        for(int x=(v?2:1);x<b;x++){
            I w=b*v+x,g=(f+x)*x;
            if(w<g+c && prefix<T>(n-1,w,g))return true;
        }
        return false;
    }
    T a=T(v)*B;
    I lo=I(a/(f+c))+1;
    if(lo>products.back())return false;
    int j=idx[lo>>shift],end=idx[(lo>>shift)+1];
    if(end-j>10)j=std::lower_bound(products.begin()+j,products.begin()+end,lo)-products.begin();
    else while(j<end&&products[j]<lo)++j;
    for(;j<int(products.size());++j){
        I p=products[j];
        if(T(f)*p>=a)break;
        if(tail(p,B,I(a-T(f)*p),T(v)))return true;
    }
    return false;
}
int main(int argc,char**argv){
    if(argc!=5)return 2;
    b=atoi(argv[1]);c=b-1;len=atoi(argv[2]);int m=atoi(argv[3]);goal=atoi(argv[4]);
    if(b<4||b>110||m<1||m>6||len<=m||len-m>6||goal<1)return 2;
    for(int i=1;i<=m;i++)extend();
    if(products.empty()){fprintf(stderr,"no products\n");return 0;}
    shift=0;while((B>>shift)>(1u<<20))++shift;
    size_t j=0;
    for(I i=0;i<=(B>>shift)+1;++i){
        while(j<products.size()&&(products[j]>>shift)<i)++j;
        idx.push_back(j);
    }
    Wide mx=1;for(int i=0;i<len+1;i++)mx*=b;
    bool stop=mx<(Wide(1)<<64)?prefix<I>(len-m,0,0):prefix<Wide>(len-m,0,0);
    fprintf(stderr,"b=%d length=%d %s cpu=%.3f\n",b,len,stop?"limit":"end",double(clock())/CLOCKS_PER_SEC);
}
