/**
 * Author: KUNWAR
 * Date:   2026-09-16
 * Time:   12:47:31
**/

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve() {
    freopen("input.txt" , "r" , stdin);
    freopen("output.txt" , "w" , stdout);
    ll n , m ; 
    cin >> n >> m ;
    ll k ; 
    cin >> k ; 
    queue<pair<ll,ll>> q ;
    ll ansx = 0 , ansy = 0 ; 
    vector<vector<ll>> vis(n + 1 , vector<ll>(m + 1 , 0));
    for(int i = 0 ; i < k ; i++) {
        ll x , y ;
        cin >> x >> y; 
        x-- ; 
        y-- ; 
        vis[x][y] = 1 ;
        ansx = x ;
        ansy = y ;
        q.push({x , y});
    }
    vector<ll> dx = {1 , -1 , 0 ,0 };
    vector<ll> dy = {0 , 0 , 1 , -1};
    while(!q.empty()) {
        auto [x , y] = q.front();
        q.pop();
        for(int i = 0 ; i < 4 ; i++) {
            ll nx = x + dx[i];
            ll ny = y + dy[i];
            if(nx >= 0 && ny >= 0 && nx < n && ny < m && vis[nx][ny] == 0) {
                vis[nx][ny] = vis[x][y] + 1 ;
                q.push({nx , ny});
            }
        }
    }
    for(int i = 0 ; i < n ; i++) {
        for(int j = 0 ; j < m ; j++) {
            if(vis[i][j] > vis[ansx][ansy]) { 
                ansx = i ;
                ansy = j ; 
            }
        } 
    }
    cout << ansx + 1 << ' ' << ansy + 1 << endl;
} 

int main() {
    // l(t);
    ll t = 1;
    while(t--) {
        solve();
    }
    return 0;
}