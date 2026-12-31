#include <bits/stdc++.h>
using namespace std;

using ll = long long ;

void solve() {
    ll n , x ; 
    cin >> n >> x ; 
    vector<ll> w(n);
    for(int i = 0 ; i < n ; i++) cin >> w[i];
    const ll inf = 1e18 ; 
    vector<pair<ll,ll>> dp((1 << n) , {inf , inf}) ;
    dp[0] = {1 ,0 } ;
    for(int mask = 0 ; mask < (1 << n) ; mask++) {
        for(int i = 0 ; i < n ; i++) {
            if((mask & (1 << i)) == 0) {
                auto [r , wt] = dp[mask];
                pair<ll, ll> next ;
                if(wt + w[i] <= x) {
                    next = {r , wt + w[i]};   
                } 
                else {
                    next = {r + 1 , w[i]};       
                }
                dp[mask | (1 << i)] = min(dp[mask | (1 << i)] , next);
            }
        }
    }
    cout << min(dp[(1 << n) - 1].first , dp[(1 << n) - 1].first) << endl;
}

int main() {
    ll t = 1; 
    // cin >> t; 
    while(t--) {
        solve();
    }
    return 0 ;
}
