#include <bits/stdc++.h>
using namespace std;
int a[16], calls=0, dead=0; unordered_map<unsigned long long,int> memo;
bool won(int p){for(int y=0;y<4;y++)for(int x=0;x<4;x++)for(auto [dx,dy]:vector<pair<int,int>>{{1,0},{0,1},{1,1},{-1,1}}){int X=x+3*dx,Y=y+3*dy;if(X<0||X>=4||Y<0||Y>=4)continue;bool ok=true;for(int j=0;j<4;j++)ok&=a[(y+j*dy)*4+x+j*dx]==p;if(ok)return true;}return false;}
bool near(int i,int j){return max(abs(i/4-j/4),abs(i%4-j%4))==1;}
int solve(int p,int l){calls++;if(won(3-p))return -1;unsigned long long k=l+1;for(int x:a)k=k*3+x;auto it=memo.find(k);if(it!=memo.end())return it->second;
vector<int> m;for(int i=0;i<16;i++)if(!a[i]&&(l<0||near(i,l)))m.push_back(i);
if(m.empty())for(int i=0;i<16;i++)if(!a[i])for(int j=0;j<16;j++)if(a[j]==3-p&&near(i,j)){m.push_back(i);break;}
if(m.empty()){if(count(a,a+16,0))dead++;return 0;}
int best=-1;for(int i:m){a[i]=p;best=max(best,-solve(3-p,i));a[i]=0;if(best==1)break;}return memo[k]=best;}
int main(){for(int i:{0,4,5}){a[i]=1;cout<<i<<" result "<<-solve(2,i)<<" calls "<<calls<<" memo "<<memo.size()<<" no-legal-before-full "<<dead<<endl;a[i]=0;}}
