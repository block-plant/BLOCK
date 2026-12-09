/**
 * Author: KUNWAR
 * Date:   2026-10-30
 * Time:   23:22:43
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

/**
@brief Lazy Update definition (Range Assignment for Bitmasks)
 */
struct UpdateNode {
    long long lazy_mask;
    bool has_pending;
    
    UpdateNode() { lazy_mask = 0; has_pending = false; } 
    UpdateNode(long long _mask) { lazy_mask = _mask; has_pending = true; }
    
    // Assignment overwrite
    void merge(const UpdateNode& other) {
        if (!other.has_pending) return;
        lazy_mask = other.lazy_mask; 
        has_pending = true;
    }
};

/**
@brief Tree Node definition (Bitwise OR for distinct colors)
 */
struct SegNode {
    long long mask;
    
    SegNode() { mask = 0; } // Identity for OR is 0
    SegNode(long long _mask) { mask = _mask; }
    
    void merge(const SegNode& left, const SegNode& right) {
        mask = left.mask | right.mask; 
    }
    
    // Assigning a single color to a whole segment makes its distinct mask exactly that color
    void applyUpdate(const UpdateNode& upd, int start, int end) {
        if (!upd.has_pending) return;
        mask = upd.lazy_mask; 
    }
};

template <typename Node, typename Update, typename T>
class LazySegmentTree {
private:
    int n;
    vector<Node> tree;
    vector<Update> lazy;

    void apply(int node, int start, int end, const Update& upd) {
        if (!upd.has_pending) return;
        tree[node].applyUpdate(upd, start, end);
        lazy[node].merge(upd);
    }

    void pushDown(int node, int start, int end) {
        if (!lazy[node].has_pending) return;
        int mid = start + (end - start) / 2;
        apply(2 * node, start, mid, lazy[node]);
        apply(2 * node + 1, mid + 1, end, lazy[node]);
        lazy[node] = Update(); 
    }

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

    void updateTree(int node, int start, int end, int l, int r, const Update& upd) {
        if (r < start || end < l) return;
        if (l <= start && end <= r) {
            apply(node, start, end, upd);
            return;
        }
        pushDown(node, start, end);
        int mid = start + (end - start) / 2;
        updateTree(2 * node, start, mid, l, r, upd);
        updateTree(2 * node + 1, mid + 1, end, l, r, upd);
        tree[node].merge(tree[2 * node], tree[2 * node + 1]);
    }

    Node queryTree(int node, int start, int end, int l, int r) {
        if (r < start || end < l) return Node();
        if (l <= start && end <= r) return tree[node];
        pushDown(node, start, end);
        int mid = start + (end - start) / 2;
        Node res;
        res.merge(queryTree(2 * node, start, mid, l, r), 
                  queryTree(2 * node + 1, mid + 1, end, l, r));
        return res;
    }

public:
    LazySegmentTree(int size) : n(size) {
        tree.assign(4 * n + 1, Node());
        lazy.assign(4 * n + 1, Update());
    }
    void build(const vector<T>& arr) { buildTree(1, 0, n - 1, arr); }
    void update(int l, int r, T val) { updateTree(1, 0, n - 1, l, r, Update(val)); }
    Node query(int l, int r) { return queryTree(1, 0, n - 1, l, r); }
};

vvll adj;
vll tin , tout , c;
vll arr ;
ll cnt = 0;

void dfs(ll u, ll p) {
    tin[u] = cnt++;
    arr.push_back(1LL << c[u]);
    for(int v : adj[u]) {
        if(v != p) {
            dfs(v, u);
        }
    }
    tout[u] = cnt - 1;
}

void solve() {
    var(ll , n , m);
    adj.assign(n + 1, vll());
    tin.assign(n + 1, 0);
    tout.assign(n + 1, 0);
    c.assign(n + 1, 0);
    f(i , 1 , n + 1) {
        cin >> c[i];
    }
    f(i , 0 , n - 1) {
        var(int, u, v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    cnt = 0;
    arr.clear();
    arr.reserve(n);
    dfs(1 , 0);
    LazySegmentTree<SegNode, UpdateNode, long long> st(n);
    st.build(arr);
    f(i , 0 , m) {
        var(int, type);
        if(type == 1) {
            var(int, v, c);
            st.update(tin[v], tout[v], 1LL << c);
        } 
        else {
            var(int, v);
            ll res_mask = st.query(tin[v], tout[v]).mask;
            cout << (__builtin_popcountll(res_mask)) << endl;
        }
    }
}

int main() {
    fastio();
    solve();
    return 0;
}