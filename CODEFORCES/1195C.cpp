#include <bits/stdc++.h>
using namespace std;

using ll = long long ;

void solve() {
    ll n ;
    cin >> n;
    vector<ll> h1(n) ;
    for(auto &x : h1) cin >> x; 
    vector<ll> h2(n);
    for(auto &x : h2) cin >> x;
    vector<vector<ll>> dp(n , vector<ll>(2));
    dp[0][0] = h1[0];
    dp[0][1] = h2[0];
    for(int i = 1 ; i < n ; i++) {
        dp[i][0] = max(dp[i - 1][0] , dp[i - 1][1] + h1[i]) ;
        dp[i][1] = max(dp[i - 1][0] + h2[i] , dp[i - 1][1]) ;
    }
    cout << max(dp[n - 1][0] , dp[n - 1][1]) << endl;
}

int main() {
    ll t = 1 ; 
    // cin >> t;
    while(t--) {
        solve();
    }
    return 0;
}
