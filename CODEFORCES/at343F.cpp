/**
 * Author: KUNWAR
 * Date:   2026-10-23
 * Time:   18:40:16
**/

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
    long long v1 = -1, c1 = 0; // Max value and its count
    long long v2 = -1, c2 = 0; // Second max value and its count

    SegNode(long long val = -1, long long count = 0) {
        v1 = val; c1 = count;
    }
    void add(long long v, long long c) {
        if(c == 0) return; // Skip empty candidates
        
        if(v == v1) {
            c1 += c;        // Same as max, add to count
        } 
        else if (v > v1) {
            v2 = v1;        // Old max gets demoted to second max
            c2 = c1;
            v1 = v;         // New max takes the top spot
            c1 = c;
        } 
        else if (v == v2) {
            c2 += c;        // Same as second max, add to count
        } 
        else if (v > v2) {
            v2 = v;         // Replaces second max
            c2 = c;
        }
    }

    void merge(const SegNode& l, const SegNode& r) {
        v1 = v2 = -1 ;
        c1 = c2 = 0 ;
        add(l.v1, l.c1);
        add(l.v2, l.c2);
        add(r.v1, r.c1);
        add(r.v2, r.c2);
    }
};

template <typename Node, typename T>
class SegmentTree {
private:
    int n;
    vector<Node> tree;

    void buildTree(int node, int start, int end, const vector<T>& arr) {
        if (start == end) {
            tree[node] = Node(arr[start] , 1);
            return;
        }
        int mid = start + (end - start) / 2;
        buildTree(2 * node, start, mid, arr);
        buildTree(2 * node + 1, mid + 1, end, arr);
        tree[node].merge(tree[2 * node], tree[2 * node + 1]);
    }

    void updateTree(int node, int start, int end, int idx, T val) {
        if (start == end) {
            tree[node] = Node(val , 1);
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
    l(n); l(q);
    auto a = in<ll>(n);
    SegmentTree<SegNode , ll> sg(n) ; 
    sg.build(a);
    while(q--) {
        l(type);
        if(type == 1) {
            var(ll , p , x);
            p-- ; 
            sg.update(p , x);
        }
        else {
            var(ll , l , r);
            l-- ; r-- ; 
            ll val = sg.query(l , r).c2  ;
            cout << val << endl; 
        }
    }
}

int main() {
    fastio();
    // l(t); 
    ll t = 1 ;
    while(t--) {
        solve();
    }
    return 0;
}