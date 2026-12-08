#include <bits/stdc++.h>
using namespace std; using U=uint64_t;
struct Key{U a,b; int l; bool operator==(const Key& o)const{return a==o.a&&b==o.b&&l==o.l;}};
U mix(U x){x^=x>>30;x*=0xbf58476d1ce4e5b9ULL;x^=x>>27;x*=0x94d049bb133111ebULL;return x^(x>>31);}
struct Hash{size_t operator()(Key k)const{return mix(k.a)^rotl(mix(k.b),23)^mix(k.l);}};
struct Entry{int8_t lo,hi,depth;};
struct Range{int lo,hi;};
int n,cap; U board,adj[64]; vector<U> lines,through[64]; unordered_map<Key,Entry,Hash> tt;
long long nodes,limit; bool aborted; 
int pop(U x){return __builtin_popcountll(x);} int bit(U x){return __builtin_ctzll(x);}
U legal(U a,U b,int l){if(pop(a)>=cap)return 0; U e=board&~(a|b);if(l<0)return e; U z=adj[l]&e;if(z)return z;for(U t=b;t;t&=t-1)z|=adj[bit(t)];return z&e;}
bool win(U a,int i){for(U w:through[i])if((a&w)==w)return true;return false;}
int potential(U a,U b,int i){int s=0;for(U w:through[i])if(!(w&b))s+=1<<(2*pop(w&a));return s;}
Range solve(U a,U b,int l,int d){
 if(++nodes>limit){aborted=true;return {-1,1};}
 if(l>=0&&win(b,l))return {-1,-1};
 U m=legal(a,b,l);if(!m)return {0,0};
 bool pa=false,pb=false;
 for(U w:lines){pa|=!(w&b);pb|=!(w&a);if(pa&&pb)break;}
 if(!pa&&!pb)return {0,0};
 Key k{a,b,l};auto it=tt.find(k);Range prior{-1,1};
 if(it!=tt.end()){prior={it->second.lo,it->second.hi};if(prior.lo==prior.hi||it->second.depth>=d)return prior;}
 for(U t=m;t;t&=t-1){int i=bit(t);if(win(a|(1ULL<<i),i))return {1,1};}
 if(d<=1)return {pa?-1:-1,pa?1:0};
 pair<int,int> moves[64];int cnt=0;
 for(U t=m;t;t&=t-1){int i=bit(t);U aa=a|(1ULL<<i),reply=legal(b,aa,i);bool bad=false;for(U u=reply;u;u&=u-1){int j=bit(u);if(win(b|(1ULL<<j),j)){bad=true;break;}}
 moves[cnt++]={bad?-100000:potential(aa,b,i)+potential(b,a,i)/2,i};}
 sort(moves,moves+cnt,greater<>());
 Range r{-1,-1};for(int j=0;j<cnt;j++){int i=moves[j].second;Range v;
 if(moves[j].first==-100000)v={-1,-1};else{auto q=solve(b,a|(1ULL<<i),i,d-1);v={-q.hi,-q.lo};}
 r.lo=max(r.lo,v.lo);r.hi=max(r.hi,v.hi);if(r.lo==1){r.hi=1;break;}
 if(aborted){r.hi=1;break;}}
 r.lo=max(r.lo,prior.lo);r.hi=min(r.hi,prior.hi);
 if(!aborted&&tt.size()<4000000)tt[k]={(int8_t)r.lo,(int8_t)r.hi,(int8_t)d};return r;
}
// Threshold proof: t=1 asks whether current player can force a win;
// t=0 asks whether current player can avoid defeat.
// Return 1 proved, -1 disproved, 0 unresolved. Opponent threshold is 1-t.
struct ProofEntry{int8_t value,depth;};
struct Slot{U a=0,b=0;int l=-1;int8_t value=0,depth=0;};
vector<Slot> proof(1<<23);size_t occupied=0;
int prove(U a,U b,int l,int d,int t){
 if(++nodes>limit){aborted=true;return 0;}
 if(l>=0&&win(b,l))return -1;
 U m=legal(a,b,l);if(!m){if(pop(a)>=cap||!((board&~(a|b))))return t==0?1:-1;bool pa=false,pb=false;for(U w:lines){pa|=!(w&b);pb|=!(w&a);}if(!pa&&!pb)return t==0?1:-1;return 0;}
 bool pa=false,pb=false;for(U w:lines){pa|=!(w&b);pb|=!(w&a);if(pa&&pb)break;}
 if(!pa&&!pb)return t==0?1:-1;
 if(t==1&&!pa)return -1;
 if(t==0&&!pb)return 1;
 Key k{a,b,2*(l+1)+t};size_t idx=Hash{}(k)&(proof.size()-1); auto &e=proof[idx]; if(e.a==k.a&&e.b==k.b&&e.l==k.l&&(e.value||e.depth>=d))return e.value;
 for(U u=m;u;u&=u-1){int i=bit(u);if(win(a|(1ULL<<i),i))return 1;}
 if(d<=1)return 0;
 pair<int,int> moves[64];int cnt=0;
 for(U u=m;u;u&=u-1){int i=bit(u);U aa=a|(1ULL<<i),reply=legal(b,aa,i);bool bad=false;
 for(U v=reply;v;v&=v-1){int j=bit(v);if(win(b|(1ULL<<j),j)){bad=true;break;}}
 if(!bad)moves[cnt++]={potential(aa,b,i)+potential(b,a,i)/2,i};}
 sort(moves,moves+cnt,greater<>());
 int ans=-1;for(int j=0;j<cnt;j++){int i=moves[j].second;int q=-prove(b,a|(1ULL<<i),i,d-1,1-t);
 if(q==1){ans=1;break;}if(q==0)ans=0;if(aborted)break;}
 if(aborted&&ans!=1)ans=0;
 if(!aborted){if(e.l==-1)occupied++;e={k.a,k.b,k.l,(int8_t)ans,(int8_t)d};}return ans;
}
void init(int z){n=z;cap=n*n/2;board=(1ULL<<(n*n))-1;lines.clear();for(auto& v:through)v.clear();fill(adj,adj+64,0);
 for(int y=0;y<n;y++)for(int x=0;x<n;x++){int i=y*n+x;for(int dy=-1;dy<=1;dy++)for(int dx=-1;dx<=1;dx++)if((dx||dy)&&x+dx>=0&&x+dx<n&&y+dy>=0&&y+dy<n)adj[i]|=1ULL<<((y+dy)*n+x+dx);
 for(auto [dx,dy]:vector<pair<int,int>>{{1,0},{0,1},{1,1},{-1,1}}){int xx=x+3*dx,yy=y+3*dy;if(xx<0||xx>=n||yy<0||yy>=n)continue;U w=0;for(int j=0;j<4;j++)w|=1ULL<<((y+j*dy)*n+x+j*dx);lines.push_back(w);for(U t=w;t;t&=t-1)through[bit(t)].push_back(w);}}
}
int main(int argc,char**argv){int z=atoi(argv[1]),maxd=atoi(argv[2]);limit=atoll(argv[3]);init(z);cout<<"board "<<n<<" cap "<<cap<<" lines "<<lines.size()<<endl;
 vector<int> opens;for(int y=0;y<(n+1)/2;y++)for(int x=0;x<=y;x++)opens.push_back(y*n+x);
 reverse(opens.begin(),opens.end());if(argc>5){string s=argv[5];opens={ (s[1]-'1')*n+s[0]-'A'};}vector<Range> rs(opens.size(),{-1,1});for(int d=argc>4?atoi(argv[4]):3;d<=maxd;d+=2){for(int j=0;j<(int)opens.size();j++){if(rs[j].lo==rs[j].hi)continue;int i=opens[j];nodes=0;aborted=false;auto start=chrono::steady_clock::now();int w=-prove(0,1ULL<<i,i,d-1,0); Range r{-1,1}; if(w==1)r={1,1}; else if(w==-1)r.hi=0; if(!aborted&&w!=1){int q=-prove(0,1ULL<<i,i,d-1,1);if(q==1)r.lo=0;else if(q==-1)r={-1,-1};}rs[j].lo=max(rs[j].lo,r.lo);rs[j].hi=min(rs[j].hi,r.hi);cout<<"depth "<<d<<" opening "<<char('A'+i%n)<<i/n+1<<" bounds "<<rs[j].lo<<" "<<rs[j].hi<<" nodes "<<nodes<<" tt "<<occupied<<" cutoff "<<aborted<<" sec "<<chrono::duration<double>(chrono::steady_clock::now()-start).count()<<endl;
 if(rs[j].lo==1){cout<<"ROOT FIRST WIN"<<endl;return 0;}}
 Range root{-1,-1};for(auto r:rs){root.lo=max(root.lo,r.lo);root.hi=max(root.hi,r.hi);}cout<<(argc>5?"SELECTED OPENING depth ":"ROOT depth ")<<d<<" bounds "<<root.lo<<" "<<root.hi<<endl;if(root.lo==root.hi)return 0;}
}
