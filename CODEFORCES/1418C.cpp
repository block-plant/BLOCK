#include <bits/stdc++.h>
using namespace std;

using ll = long long ;

void solve() {
    ll n ; 
    cin >> n ; 
    vector<ll> a(n);
    for(auto&x : a) cin >> x;
    vector<vector<ll>> dp(n + 2 , vector<ll>(2 , 0));
    for(int i = n - 1 ; i >= 0 ; i--) {
        dp[i][0] = min(dp[i + 1][1] + a[i] , dp[i + 2][1] + a[i] + ((i + 1 < n) ? a[i + 1] : 0)) ;
        dp[i][1] = min(dp[i + 1][0] , dp[i + 2][0]);
    } 
    cout << dp[0][0] << endl;
}

int main() {
    ll t ; 
    cin >> t;
    while(t--) {
        solve();
    }
    return 0 ; 
}
