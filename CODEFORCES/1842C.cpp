#include <bits/stdc++.h>
using namespace std;

using ll = long long ;

void solve() {
    ll n ; 
    cin >> n ; 
    vector<ll> a(n) ;
    for(auto&x : a) cin >> x;
    vector<ll> dp(n + 1 , 0);
    vector<ll> tt(n + 1 , LLONG_MIN);
    for(int i = 0 ; i < n ; i++) {
        dp[i] = (i > 0) ? dp[i - 1] : 0;
        dp[i] = max(dp[i] , (i + 1) + tt[a[i]]);
        tt[a[i]] = max(tt[a[i]] , ((i > 0) ? dp[i - 1] : 0) - i);
    }
    cout << dp[n - 1] << endl ;
}

int main() {
    ll t ;
    cin >> t; 
    while(t--) {
        solve();
    }
}
