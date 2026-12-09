/**
 * Author: KUNWAR
 * Date:   2026-10-29
 * Time:   22:23:49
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
 * @brief Lazy Update definition (Single Responsibility)
 * Modify to change update logic (e.g., Add, Set, Multiply)
 */
struct UpdateNode {
    long long lazy_val;
    bool has_pending;
    
    UpdateNode() { lazy_val = 0; has_pending = false; } // Identity update
    UpdateNode(long long _val) { lazy_val = _val; has_pending = true; }
    
    // Accumulate a new update onto this pending update
    void merge(const UpdateNode& other) {
        if (!other.has_pending) return;
        lazy_val ^= other.lazy_val; 
        has_pending = (lazy_val != 0);
    }
};

/**
 * @brief Tree Node definition (Single Responsibility)
 * Modify to change tree purpose (e.g., Min, Max, Sum, GCD)
 */
struct SegNode {
    long long val;
    
    SegNode() { val = 0; } // Identity element
    SegNode(long long _val) { val = _val; }
    
    void merge(const SegNode& left, const SegNode& right) {
        val = left.val + right.val; // Merge logic
    }
    
    // Apply a pending update to this node's value
    void applyUpdate(const UpdateNode& upd, int start, int end) {
        if (!upd.has_pending || upd.lazy_val == 0) return;
        long long length = end - start + 1;
        val = length - val; // e.g., Range Sum + Range Add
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
        lazy[node] = Update(); // Reset to identity after pushing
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

void solve() {
    l(n);
    vll in(n + 1) , out(n + 1);
    vvll adj(n + 1);
    f(i , 2 , n + 1) {
        l(p);
        adj[p].push_back(i);
        adj[i].push_back(p);
    }
    ll timer = -1;
    auto dfs = [&](auto&self , ll node , ll p = -1) -> void {
        in[node] = ++timer ; 
        for(auto x : adj[node]) {
            if(x != p) {
                self(self , x , node);
            }
        } 
        out[node] = timer ;
    };
    dfs(dfs , 1);
    vll r(n + 1, 0);
    f(i , 1 , n + 1) cin >> r[i];
    vll mp(n, 0); 
    f(i , 1 , n + 1) {
        mp[in[i]] = r[i];
    }
    LazySegmentTree<SegNode , UpdateNode , ll> sg(n);
    sg.build(mp);
    l(q);
    while(q--) {
        string s ;
        cin >> s ; 
        if(s == "get") {
            l(v);
            cout << sg.query(in[v] , out[v]).val << endl; 
        }
        else {
            l(v);
            sg.update(in[v] , out[v] , 1);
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