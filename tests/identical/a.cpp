#include<bits/stdc++.h>
using namespace std;
#define fast_io ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define int long long
#define pb push_back
const int INF = 1e18;
#define setnumber __builtin_popcount
#define endl "\n" 
const int MOD = 1e9 + 7;
void solve()
{
int n,Ax,Ay,Bx,By;
cin>>n>>Ax>>Ay>>Bx>>By;
vector<pair<int,int>> a;
a.push_back({Ax,Ay});
a.pb({Bx,By});

vector<int> tempx(n);
vector<int> tempy(n);

set<int> x;
for(int i=0;i<n;i++){
    cin>>tempx[i];
}

for(int i=0;i<n;i++){
    cin>>tempy[i];
}

for(int i=0;i<n;i++){
    a.pb({tempx[i],tempy[i]});
    x.emplace(tempx[i]);
}



x.emplace(Ax);
x.emplace(Bx);


sort(a.begin(),a.end());

map<int,int> fmini;
map<int,int> fmaxi;


// for(auto x:a){
//     cout<<x.first<<" "<<x.second<<endl;
// }
// cout<<endl;
// return;


for(int i=0;i<a.size();i++){
    if(fmini.find(a[i].first)==fmini.end()) fmini[a[i].first]=a[i].second;
    if(fmaxi.find(a[i].first)==fmaxi.end()) fmaxi[a[i].first]=a[i].second;
    fmini[a[i].first]=min(a[i].second,fmini[a[i].first]);
    fmaxi[a[i].first]=max(a[i].second,fmaxi[a[i].first]);
}




vector<int> spec(x.begin(),x.end());
int s=spec.size();
vector<vector<int>> dp(spec.size(),vector<int>(2,INF));
dp[0][0]=0;
dp[0][1]=0;


for(int i=1;i<spec.size();i++){
    int dftx=fmaxi[spec[i-1]]-fmini[spec[i-1]];
    dp[i][1]=min(dp[i][1],dp[i-1][1]+spec[i]-spec[i-1]+(2*dftx)+abs(fmaxi[spec[i]]-fmaxi[spec[i-1]]));
    dp[i][1]=min(dp[i][1],dp[i-1][0]+spec[i]-spec[i-1]+(dftx)+abs(fmaxi[spec[i]]-fmaxi[spec[i-1]]));
    dp[i][1]=min(dp[i][1],dp[i-1][1]+spec[i]-spec[i-1]+(dftx)+abs(fmaxi[spec[i]]-fmini[spec[i-1]]));
    dp[i][1]=min(dp[i][1],dp[i-1][0]+spec[i]-spec[i-1]+(2*dftx)+abs(fmaxi[spec[i]]-fmini[spec[i-1]]));


    dp[i][0]=min(dp[i][0],dp[i-1][1]+spec[i]-spec[i-1]+(2*dftx)+abs(fmini[spec[i]]-fmaxi[spec[i-1]]));
    dp[i][0]=min(dp[i][0],dp[i-1][0]+spec[i]-spec[i-1]+(dftx)+abs(fmini[spec[i]]-fmaxi[spec[i-1]]));
    dp[i][0]=min(dp[i][0],dp[i-1][1]+spec[i]-spec[i-1]+(dftx)+abs(fmini[spec[i]]-fmini[spec[i-1]]));
    dp[i][0]=min(dp[i][0],dp[i-1][0]+spec[i]-spec[i-1]+(2*dftx)+abs(fmini[spec[i]]-fmini[spec[i-1]]));
}


cout<<min(dp[spec.size()-1][0],dp[spec.size()-1][1])<<endl;

}
int32_t main()
{
fast_io;
int t;
cin >> t;
while (t--)
{
solve();
}
return 0;
}