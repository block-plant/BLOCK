#include <bits/stdc++.h>
using namespace std;

using ll = long long ;

void solve() {
    ll n ; 
    cin >> n ; 
    vector<ll> a(n);
    for(auto&x : a) cin >> x; 
    vector<ll> pref(n);
    vector<ll> suff(n);
    suff[n - 1] = 1 ;
    for(int i = n - 2 ; i >= 0 ; i--) {
        if(a[i] < a[i + 1]) suff[i] = suff[i + 1] + 1;
        else suff[i] = 1 ;
    }
    pref[0] = 1 ;
    for(int i = 1 ; i < n ; i++) {
        if(a[i - 1] < a[i]) pref[i] = pref[i - 1] + 1;
        else pref[i] = 1 ;
    }
    ll ans = 0 ;
    for(int i = 0 ; i < n ; i++) {
        ll prev = (i > 0) ? pref[i - 1] : 0 ;
        ll nxt = (i < n - 1) ? suff[i + 1] : 0 ;
        if((i > 0 && i < n - 1) && a[i - 1] < a[i + 1]) ans = max(ans , prev + nxt);
        ans = max(ans , pref[i]);
    }
    cout << ans << endl;
}

int main() {
    ll t = 1 ;
    // cin >> t;
    while(t--) {
        solve();
    }
    return 0 ;
}
