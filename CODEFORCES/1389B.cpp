#include <bits/stdc++.h>
using namespace std;

using ll = long long ;

void solve() {
    ll n , k , z ; 
    cin >> n >> k >> z ; 
    vector<ll> a(n);
    for(auto&x : a) cin >> x ; 
    vector<vector<vector<ll>>> dp(k + 1 , vector<vector<ll>>(z + 1 , vector<ll>(2 , -1e18)));
    dp[0][0][1] = a[0];
    for(int i = 1 ; i <= k ; i++) {
        for(int l = 0 ; l <= z ; l++) {
            if(i - 2 * l < 0) continue ;
            dp[i][l][0] = max(dp[i - 1][l][0] , dp[i - 1][l][1]) + a[i - 2 * l];
            dp[i][l][1] = ((l > 0) ? dp[i - 1][l - 1][0] : 0) + a[i - 2 * l];
        }
    }
    ll ans = LLONG_MIN ;
    for(int i = 0 ; i <= z ; i++) {
        ans = max({ans , dp[k][i][0] , dp[k][i][1]}) ;
    }
    cout << ans << endl ;
}

int main() {
	ll t; 
	cin >> t; 
	while(t--) {
	    solve();
	}
    return 0 ;
}
