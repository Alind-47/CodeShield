#include<bits/stdc++.h>
using namespace std;
#define fast_io ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define int long long
#define pb push_back
const int INF = 1e18;
const int MOD = 1e9 + 7;

// Binary search on answer for minimum capacity
bool canShip(vector<int>& weights, int cap, int days) {
    int cur = 0, need = 1;
    for (int w : weights) {
        if (cur + w > cap) { need++; cur = 0; }
        cur += w;
    }
    return need <= days;
}

int32_t main()
{
    fast_io;
    int n, days;
    cin >> n >> days;
    vector<int> weights(n);
    for (auto &w : weights) cin >> w;

    int lo = *max_element(weights.begin(), weights.end());
    int hi = accumulate(weights.begin(), weights.end(), 0LL);

    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (canShip(weights, mid, days)) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << endl;
    return 0;
}
