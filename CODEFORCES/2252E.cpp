/**
 * Author: KUNWAR
 * Date:   2026-08-11
 * Time:   23:11:30
**/

#include <bits/stdc++.h>
using namespace std;
using ll = long long ;
const ll MOD = 1e9 + 7;
ll dp[62][2][2][2];
ll n;

ll solve(int i , bool t1 , bool t2 , int y) {
    if(i == 0) {
        int c = y;
        int nt = (n >> 0) & 1;
        if(!t1 && c > nt) return 0;
        if(!(t2 || y == 1)) return 0;
        return 1;
    }
    if(dp[i][t1][t2][y] != -1) {
        return dp[i][t1][t2][y];
    }
    ll ans = 0;
    int ni = (n >> i) & 1;
    for(int d = 0 ; d <= 1 ; d++) {
        if(y == 1 && d == 1) continue;
        for(int w = 0 ; w <= 1 ; w++) {
            if(d == 0 && w == 1) continue; 
            if(d == 1 && !t2 && w == 0) continue;
            int ci = y | w;
            if(!t1 && ci > ni) continue;
            bool nextT1 = t1 || (ci < ni);
            bool nextT2 = t2 || (d == 1);
            ans = (ans + solve(i - 1, nextT1 , nextT2 , d)) % MOD;
        }
    }
    return dp[i][t1][t2][y] = ans % MOD;
}

void solve() {
    ll h ;
    cin >> h ; 
    n = h;
    memset(dp, -1, sizeof(dp));
    ll res = solve(60, false, false, 0) % MOD;
    cout << res % MOD << endl ;
}

int main() {   
    ll t ;
    cin >> t ;
    while(t--) {
        solve() ;
    }
    return 0;
}