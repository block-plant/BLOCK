/**
 * Author: KUNWAR
 * Date:   2026-10-26
 * Time:   18:31:46
**/

#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

// --- Type Definitions ---
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;
using vs = vector<string>;
using vc = vector<char>;
using vb = vector<bool>;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vpii = vector<pii>;
using vpll = vector<pll>;
using vvi = vector<vi>;
using vvll = vector<vll>;
using ld = long double;

// --- Macros ---
#define f(i,a,b) for(ll i=a;i<b;i++)
#define fr(i,a,b) for(ll i=a;i>=b;i--)
#define fkv(k, v, m) for(auto &[k, v] : m)
#define all(x) (x).begin(), (x).end()
#define get_sum(v, total) for(auto &x : v) total += x
#define cn continue
#define op(x) cout << x << "\n"

// --- Input Macros ---
#define read(...) __VA_ARGS__; read_input(__VA_ARGS__)
void read_input() {}
template<typename T, typename... Args>
void read_input(T& first, Args&... rest) { cin >> first; read_input(rest...); }
#define var(type, ...) type __VA_ARGS__; read_input(__VA_ARGS__)
#define i(x) int x; cin >> x
#define l(x) long long x; cin >> x
#define s(x) string x; cin >> x
#define c(x) char x; cin >> x

void fastio() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
}

const ll MAX_BIT = 30 ;

template <typename T> vector<T> in(int n) { vector<T> v(n); for (T &x : v) cin >> x; return v; }
template <typename T> void out(const vector<T> &v) { for (const T &x : v) cout << x << ' '; cout << '\n'; }
template <typename T> vector<vector<T>> create2D(size_t rows, size_t cols, T default_value = T{}) { return vector<vector<T>>(rows, vector<T>(cols, default_value)); }
template <typename T> vector<vector<T>> in2D(int r, int c) { auto v = create2D<T>(r, c); for (auto &row : v) for (T &cell : row) cin >> cell; return v; }
template <typename T> void out2D(const vector<vector<T>>& vec) { for (size_t i = 0; i < vec.size(); ++i) { for (size_t j = 0; j < vec[i].size(); ++j) { cout << vec[i][j] << (j < vec[i].size() - 1 ? " " : ""); } cout << "\n"; } }

/**
 * @brief Node definition (Single Responsibility)
 * Modify to change tree purpose (Min, Max, Sum, GCD)
 */
struct SegNode {
    long long val;
    SegNode() { val = (1LL << 30) - 1; } // Identity element (0 for sum, INF for min)
    SegNode(long long _val) { val = _val; }
    void merge(const SegNode& left, const SegNode& right) {
        val = left.val & right.val; // Merge logic
    }
};

template <typename Node, typename T>
class SegmentTree {
private:
    int n;
    vector<Node> tree;

    void buildTree(int node, int start, int end, const vector<T>& arr) {
        if (start == end) {
            tree[node] = Node(arr[start]);
            return;
        }
        int mid = start + (end - start) / 2;
        buildTree(2 * node, start, mid, arr);
        buildTree(2 * node + 1, mid + 1, end, arr);
        tree[node].merge(tree[2 * node], tree[2 * node + 1]);
    }

    void updateTree(int node, int start, int end, int idx, T val) {
        if (start == end) {
            tree[node] = Node(val);
            return;
        }
        int mid = start + (end - start) / 2;
        if (idx <= mid) updateTree(2 * node, start, mid, idx, val);
        else updateTree(2 * node + 1, mid + 1, end, idx, val);
        tree[node].merge(tree[2 * node], tree[2 * node + 1]);
    }

    Node queryTree(int node, int start, int end, int l, int r) const {
        if (r < start || end < l) return Node();
        if (l <= start && end <= r) return tree[node];
        int mid = start + (end - start) / 2;
        Node res;
        res.merge(queryTree(2 * node, start, mid, l, r), 
                  queryTree(2 * node + 1, mid + 1, end, l, r));
        return res;
    }

public:
    SegmentTree(int size) : n(size) {
        tree.assign(4 * n + 1, Node());
    }
    void build(const vector<T>& arr) { buildTree(1, 0, n - 1, arr); }
    void update(int idx, T val) { updateTree(1, 0, n - 1, idx, val); }
    Node query(int l, int r) const { return queryTree(1, 0, n - 1, l, r); }
};

// Usage: SegmentTree<SegNode, long long> st(n); st.build(arr);
void solve() {
    l(n);
    l(m);
    vector<pair<pll , ll>> arr(m);
    f(i , 0 , m) {
        var(ll , l , r , q);
        l-- ; 
        r-- ; 
        arr[i] = {{l , r} , q};
    }
    vll a(n , 0);
    vll sum(n , 0);
    f(i , 0 , MAX_BIT) {
        fill(all(sum), 0);
        for(int j = 0 ; j < m ; j++) {
            if((arr[j].second >> i) & 1) {
                auto [x , y] = arr[j].first;
                sum[x]++ ;
                if(y + 1 < n) {
                    sum[y + 1]-- ; 
                } 
            }
        }
        for(int k = 0 ; k < n ; k++) {
            if(k > 0) sum[k] += sum[k - 1] ;
            if(sum[k] > 0) a[k] = a[k] | (1 << i);
        }
    }
    SegmentTree<SegNode , ll> sg(n);
    sg.build(a);
    bool done = true;
    for(int i = 0 ; i < m ; i++) {
        auto [l , r] = arr[i].first ;
        ll query = sg.query(l , r).val ;
        if(query != arr[i].second) {
            done = false ;
            break;
        }
        if(!done) break;
    }
    if(done) {
        cout << "YES" << endl;
        out(a);
    }
    else {
        cout << "NO" << endl;
    } 
}

int main() {
    fastio();
    // l(t);
    ll t = 1;
    while(t--) {
        solve();
    }
    return 0;
}