// Independent verification of the central opening, with padded-row bitboards.
// An unclear no-move state is always treated as failure to prove P1's win.
#include <bits/stdc++.h>
using namespace std;using U=uint64_t;
U mask,nb[64];vector<U> lines,cell[64];int n,cap,horizon;long long nodes=0,budget; bool cutoff=false;
struct Entry{U a=0,b=0;int last=-1;int8_t val=0;};
vector<Entry> tab(1<<24);
U hash64(U a){a^=a>>30;a*=0xbf58476d1ce4e5b9ULL;a^=a>>27;a*=0x94d049bb133111ebULL;return a^(a>>31);}
bool four(U a){for(int s:{1,7,8,9}){U t=a&(a>>s);if(t&(t>>(2*s)))return true;}return false;}
int pc(U a){return __builtin_popcountll(a);}int idx(U a){return __builtin_ctzll(a);}
U moves(U own,U opp,int l){if(pc(own)>=cap)return 0;U e=mask&~(own|opp),m=nb[l]&e;if(m)return m;while(opp){m|=nb[idx(opp)];opp&=opp-1;}return m&e;}
int score(U a,U b,int i){int v=0;for(U w:cell[i])if(!(w&b))v+=1<<(pc(w&a)*2);return v;}
bool prove(U a,U b,int last,bool first){
 if(++nodes>budget){cutoff=true;return false;}
 if(four(a))return true;if(four(b))return false;if(pc(a|b)>=horizon)return false;
 bool possible=false;for(U w:lines)if(!(w&b)){possible=true;break;}if(!possible)return false;
 U own=first?a:b,opp=first?b:a,m=moves(own,opp,last);if(!m)return false;
 size_t h=(hash64(a)^rotl(hash64(b),23)^hash64(2*last+first))&(tab.size()-1);
 Entry& e=tab[h];int key=2*last+first;if(e.last==key&&e.a==a&&e.b==b)return e.val;
 pair<int,int> list[64];int cnt=0;
 for(U t=m;t;t&=t-1){int i=idx(t);U oo=own|(1ULL<<i);
 if(four(oo))return first;
 // If next player has an immediate win, this reply is decided exactly.
 U r=moves(opp,oo,i);bool danger=false;for(U u=r;u;u&=u-1)if(four(opp|(u&-u))){danger=true;break;}
 if(danger && pc(a|b)+2<=horizon)continue;
 list[cnt++]={score(oo,opp,i)+score(opp,own,i)/2,i};
 }
 sort(list,list+cnt,greater<>());
 bool res=!first;
 for(int j=0;j<cnt;j++){int i=list[j].second;U z=1ULL<<i;
 bool q=first?prove(a|z,b,i,false):prove(a,b|z,i,true);
 if(cutoff)return false;
 if(q==first){res=first;break;}
 }
 e={a,b,key,(int8_t)res};return res;
}
// Extract a strategy: each reachable P1 state gets one proved winning move.
map<tuple<U,U,int>,int> strategy;
void extract(U a,U b,int l,bool first){
 if(four(a))return;
 if(four(b))throw runtime_error("opponent won");
 U m=moves(first?a:b,first?b:a,l);if(!m)throw runtime_error("no moves");
 if(first){
 auto k=make_tuple(a,b,l);if(strategy.count(k))return;
 for(U t=m;t;t&=t-1){int i=idx(t);if(four(a|(1ULL<<i))){return;}}
 vector<pair<int,int>> order;for(U t=m;t;t&=t-1){int i=idx(t);order.push_back({score(a|(1ULL<<i),b,i)+score(b,a,i)/2,i});}
 sort(order.rbegin(),order.rend());
 for(auto [s,i]:order){if(prove(a|(1ULL<<i),b,i,false)){strategy[k]=i;extract(a|(1ULL<<i),b,i,false);return;}if(cutoff)throw runtime_error("budget");}
 throw runtime_error("no winning move");
 }
 for(U t=m;t;t&=t-1){int i=idx(t);extract(a,b|(1ULL<<i),i,true);}
}
int main(int argc,char**argv){n=atoi(argv[1]);budget=atoll(argv[2]);cap=n*n/2;
 for(int y=0;y<n;y++)for(int x=0;x<n;x++){int i=y*8+x;mask|=1ULL<<i;for(int dy=-1;dy<=1;dy++)for(int dx=-1;dx<=1;dx++)if((dx||dy)&&x+dx>=0&&x+dx<n&&y+dy>=0&&y+dy<n)nb[i]|=1ULL<<((y+dy)*8+x+dx);
 for(auto [dx,dy]:vector<pair<int,int>>{{1,0},{0,1},{1,1},{-1,1}}){if(x+3*dx<0||x+3*dx>=n||y+3*dy<0||y+3*dy>=n)continue;U w=0;for(int j=0;j<4;j++)w|=1ULL<<((y+j*dy)*8+x+j*dx);lines.push_back(w);for(U t=w;t;t&=t-1)cell[idx(t)].push_back(w);}}
 int c=n/2*8+n/2;for(int i:{c-8,c-9}){bool ok=false;for(horizon=9;horizon<=49;horizon+=2){fill(tab.begin(),tab.end(),Entry{});nodes=0;cutoff=false;bool w=prove(1ULL<<c,1ULL<<i,i,true);cerr<<"reply "<<i<<" horizon "<<horizon<<" nodes "<<nodes<<" win "<<w<<" cutoff "<<cutoff<<endl;if(w){extract(1ULL<<c,1ULL<<i,i,true);cerr<<"strategy "<<strategy.size()<<endl;ok=true;break;}}if(!ok)throw runtime_error("proof failed");}
 cout<<"{";
 bool comma=false;for(auto [k,i]:strategy){auto [a,b,l]=k;if(comma)cout<<",";comma=true;cout<<"\n\""<<hex<<a<<":"<<b<<":"<<dec<<l<<"\":"<<i;}
 cout<<"\n}\n";
}
