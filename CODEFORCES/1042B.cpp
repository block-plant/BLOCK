#include <bits/stdc++.h>
using namespace std;

using ll = long long ; 

void solve() {
    ll n; 
    cin >> n ;
    vector<ll> dp(8 , 1e9);
    dp[0]= 0;
    for(int i = 0 ; i < n ; i++) {
        ll cost ;
        string s ; 
        cin >> cost >> s ; 
        ll j = 0 ;
        for(auto c : s) {
            j |= (1 << (c - 'A'));
        }
        for(int mask = 0 ; mask < 8 ; mask++) {
            dp[mask | j] = min(dp[mask | j] , dp[mask] + cost);
        } 
    }
    if(dp[7] == 1e9) cout << -1 << endl;
    else cout << dp[7] << endl;
}

int main() {
    ll t = 1;
    // cin >> t ; 
    while(t--) {
        solve();
    }
    return 0 ;
}
