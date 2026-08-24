#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 3e5 + 5 ; 
ll l[N], r[N], f[N], ans[N], M = 1e9 + 7;

void dfs(int u) {
    if(!l[u]) { 
        f[u] = 2; 
        return; 
    }
    dfs(l[u]); 
    dfs(r[u]);
    f[u] = (f[l[u]] + f[r[u]] + 2) % M;
}

void dfs2(int u) {
    if(!l[u]) return; 
    ans[l[u]] = (ans[u] + f[l[u]] - 1 + M) % M;
    ans[r[u]] = (ans[u] + f[r[u]] - 1 + M) % M;
    dfs2(l[u]);
    dfs2(r[u]);
}

void solve() {
    int n ; 
    cin >> n; 
    for(int i = 1 ; i <= n ; i++) {
        cin >> l[i] >> r[i];
    }
    dfs(1);
    ans[1] = (f[1] - 1 + M) % M;
    dfs2(1);
    for(int i = 1 ; i <= n ; i++) {
        cout << ans[i] << ' ' ;
    }
    cout << endl;
}

int main() {
    int t ;
    cin >> t; 
    while(t--) {
        solve();
    }
}
