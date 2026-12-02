#include <bits/stdc++.h>
using namespace std;

// ---------- Typen & Konstanten ----------
using ll = long long;
using ld = long double;
using pii = pair<int,int>;
const int INF = 1e9;
const ll LINF = (ll)4e18;
const ll MOD = 1e9+7;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr);
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) (int)(x).size()

#define dp_lower_bound(x,i,y) lower_bound((x).begin(), (x).end(), x[(i)-1] - (y)) - (x).begin()
//wahrscheinlich doch nicht so praktisch
#define dp_min(x,i,j,y) min(x[i], x[j] + y)
#define matrix(T) vector<vector<T>>
#define dp_vector(n,m,T) vector<vector<T>>(n, vector<T>(m, 0))
#define ff(start,n,start2,m) for(int i=start;i<=n;i++) for(int j=start2;j<=m;j++)
#define fff(start,n,start2,m,start3,o) for(int i=start;i<=n;i++) for(int j=start2;j<=m;j++) for(int l=start3;l<=o;l++)
#define coun(a) count(a.begin(),a.end())
#define coun0(a) count(a.begin(), a.end(), 0)


//Sortier-Objekte
enum class Cmp { Up, Down };

template<typename T>
void sort_vec(vector<T>& v, Cmp cmp) {
    if (cmp == Cmp::Up)
        std::sort(v.begin(), v.end());
    else
        std::sort(v.begin(), v.end(), std::greater<T>());
}

template<typename T, typename KeyFunc>
void sort_vec(vector<T>& v, Cmp cmp, KeyFunc key) {
    if (cmp == Cmp::Up) {
        std::sort(v.begin(), v.end(), [&](const T& x, const T& y) {
            return key(x) < key(y);
        });
    } else {
        std::sort(v.begin(), v.end(), [&](const T& x, const T& y) {
            return key(x) > key(y);
        });
    }
}

template <typename T>
T difference(T a, T b) {
    return (a > b) ? (a - b) : (b - a);
}

ll gcdll(ll a, ll b) {
    while (b) {
        ll t = a % b; a = b; b = t;
    } return a;
}

ll lcm(ll a, ll b) {
    if (a == 0 || b == 0) return 0;
    return a / gcdll(a, b) * b;
}

// ALLGEMEINE METHODE ZUR UMWANDLUNG FALLS NOCH EINE CHESS AUFGABE KOMMT ODER ÄHNLICHES
int letter_to_number(char c) {
    if (c >= 'a' && c <= 'z') return c - 'a' + 1;
    if (c >= 'A' && c <= 'Z') return c - 'A' + 1;
    return -1;
}
//nicht allgemeine umwandlungsmethode!!! nur für chess!!!!!!!
vector<int> string_to_numbers(const string& s) {
    vector<int> res;
    for (char c : s) {
        int val = letter_to_number(c);
        if (val != -1) res.push_back(val);
    }
    return res;
}

// ---------- Array-Input-Output ----------
template<typename T>
vector<T> read_array(int n) {
    vector<T> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    return a;
}

template <typename T>
vector<vector<T>> read_matrix(int n, int m) {
    vector<vector<T>> a(n, vector<T>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> a[i][j];
        }
    }
    return a;
}

template<typename T>
void print_array(const vector<T>& a) {
    for (int i = 0; i < (int)sz(a); i++) {
        cout << a[i] << (i+1 == (int)sz(a) ? '\n' : ' ');
    }
}
// statt: print_array(vector<int>(result.begin()+1, result.end()));
template<typename T>
void print_array_one_based(const vector<T>& a) {
    for (int i = 0; i < (int)sz(a); i++) {
        cout << a[i] << (i+1 == (int)sz(a) ? '\n' : ' ');
    }
}
template<typename T>
void print_array_lines(const vector<T>& a) {
    for (int i = 0; i < (int)sz(a); i++) {
        cout << a[i] << '\n';
    }
}

// fast reset array
template<typename T>
void reset_vec(vector<T>& v, T val = 0) {
    fill(all(v), val);
}

// Liest m Zeilen mit jeweils k Werten und gibt einen Vektor von Tupeln zurück
template<typename... Args>
vector<tuple<Args...>> read_tuples(int m) {
    vector<tuple<Args...>> res;
    res.reserve(m);
    for (int i = 0; i < m; i++) {
        tuple<Args...> t;
        // Hilfsfunktion: liest alle Elemente in das Tuple
        auto read_into_tuple = [&](auto&... elems) {
            ((cin >> elems), ...);
        };
        apply(read_into_tuple, t);
        res.push_back(t);
    }
    return res;
}

//fibonacci (n+1)
ll fib(int n) {
    ll a = 1, b = 1;
    for (int i = 2; i <= n; i++) {
        ll c = a + b;
        a = b;
        b = c;
    }
    return b;
}

long long modpow(long long a, long long e, long long mod) {
    if(mod==0) {
        return 0;
    }
    a %= mod;
    if(a < 0) a += mod;
    long long res = 1 % mod;
    while(e > 0) {
        if(e & 1LL) res = (long long)((__int128)res * a % mod);
        a = (long long)((__int128)a * a % mod);
        e >>= 1LL;
    }
    return res;
}

// DP-TEMPLATE: dp_1d_template
// Zweck: allgemeines 1D-DP. init setzt Basiswerte, step führt Übergänge für Index i aus.
template<typename T>
void dp_1d_template(int n,
                    vector<T>& dp,
                    function<void(vector<T>&)> init,
                    function<void(int,vector<T>&)> step) {
    dp.assign(n+1, T());
    init(dp);                     // caller setzt dp[0..n] Basis
    for(int i = 0; i < n; ++i)    // i-Loop: caller definiert Bedeutung von i
        step(i, dp);
}

// DP-TEMPLATE: dp_2d_template
// Zweck: allgemeines 2D-DP. init initialisiert dp (Basisfälle), trans berechnet dp[i][j].
template<typename T>
void dp_2d_template(int n, int m,
                    vector<vector<T>>& dp,
                    function<void(std::vector<vector<T>>&)> init,
                    function<void(int,int,vector<vector<T>>&)> trans) {
    dp.assign(n+1, vector<T>(m+1));
    init(dp);                       // z.B. dp[i][0], dp[0][j] setzen
    ff(1,n,1,m) trans(i, j, dp);
}

// DP-TEMPLATE: dp_2d_roll_template
// Zweck: 2D-DP mit Rolling-Array (nur zwei Zeilen halten). init_row bereitet Zeile vor, trans_cell füllt Zelle.
template<typename T>
void dp_2d_roll_template(int n, int m,
                         vector<vector<T>>& dp2, // size 2 x (m+1)
                         function<void(vector<T>&)> init_row,
                         function<void(int,int,vector<vector<T>>&)> trans_cell) {
    dp2.assign(2, vector<T>(m+1));
    init_row(dp2[0]);
    for(int i = 1; i <= n; ++i) {
        init_row(dp2[i & 1]);
        for(int j = 1; j <= m; ++j)
            trans_cell(i, j, dp2);
    }
}

// DP-TEMPLATE: dp_3d_template
// Zweck: allgemeines 3D-DP. init setzt Startwerte, trans liest dp[i][j][k] und schreibt dp[i+1]...
template<typename T>
void dp_3d_template(int n, int m, int o,
                    vector<vector<vector<T>>>& dp,
                    function<void(vector<vector<vector<T>>>&)> init,
                    function<void(int,int,int,vector<vector<vector<T>>>&)> trans) {
    dp.assign(n+1, vector<vector<T>>(m+1, vector<T>(o+1)));
    init(dp);   // z.B. alle auf -LINF und dp[0][0][0]=0
    fff(0,n-1,0,m,0,o) trans(i, j, l, dp);
}

// DP-TEMPLATE: dp_mask_template
// Zweck: allgemeines Bitmask-DP. init_all setzt dp[mask], trans_mask verarbeitet einen Masken‑Zustand.
template<typename T>
void dp_mask_template(int full,
                      vector<T>& dp,
                      function<void(vector<T>&)> init_all,
                      function<void(int,vector<T>&)> trans_mask) {
    dp.assign(full, T());
    init_all(dp);
    for(int mask = 0; mask < full; ++mask)
        trans_mask(mask, dp);
}

// DP-TEMPLATE: dp_tree_template
// Zweck: Tree-DP. pre initialisiert, post aggregiert Kinder. dp ist caller-Array (size n+1).
template<typename T>
void dp_tree_template(int n, const vector<vector<int>>& g, int root,
                      vector<T>& dp,
                      function<void(int,int,vector<T>&)> pre,
                      function<void(int,int,vector<T>&)> post) {
    dp.assign(n+1, T());
    function<void(int,int)> dfs = [&](int v, int p){
        pre(v, p, dp);
        for(int u : g[v]) if(u != p) dfs(u, v);
        post(v, p, dp);
    };
    dfs(root, -1);
}


// Baut einen ungerichteten Graphen mit Gewichten
//Keine struct sonst unleserlich in idea siehe:
//auto g = GraphBuilderUndirected<false>::build(n, edges);
//auto gi = GraphBuilderUndirected<true>::build(n, edges);
vector<vector<pii>> build_undirected_graph(int n, const vector<tuple<int,int,int>>& edges) {
    vector<vector<pii>> g(n+1);
    for (auto [a,b,w] : edges) {
        g[a].push_back({b,w});
        g[b].push_back({a,w});
    }
    return g;
}

// Baut einen ungerichteten Graphen mit Gewichten und Index
vector<vector<tuple<int,int,int>>> build_undirected_graph_indexed(int n, const vector<tuple<int,int,int>>& edges) {
    vector<vector<tuple<int,int,int>>> g(n+1);
    for (int i = 0; i < (int)sz(edges); i++) {
        auto [a,b,w] = edges[i];
        g[a].push_back({b,w,i+1});
        g[b].push_back({a,w,i+1});
    }
    return g;
}

// Baut einen gerichteten Graphen mit Gewichten
vector<vector<pii>> build_directed_graph(int n, const vector<tuple<int,int,int>>& edges) {
    vector<vector<pii>> g(n+1);
    for (auto [a,b,w] : edges) g[a].emplace_back(b,w);
    return g;
}

// Baut einen gerichteten Graphen mit Gewichten und Index
vector<vector<tuple<int,int,int>>> build_directed_graph_indexed(int n, const vector<tuple<int,int,int>>& edges) {
    vector<vector<tuple<int,int,int>>> g(n+1);
    for (int i = 0; i < (int)sz(edges); i++) {
        auto [a,b,w] = edges[i];
        g[a].push_back({b,w,i+1});
    }
    return g;
}

// Baut einen ungerichteten Graphen ohne Gewichte
vector<vector<int>> build_undirected_graph_unweighted(int n, const vector<tuple<int,int>>& edges) {
    vector<vector<int>> g(n+1);
    for (auto [a,b] : edges) {
        g[a].push_back(b);
        g[b].push_back(a);
    }
    return g;
}

// Baut einen ungerichteten Graphen ohne Gewichte mit Index
vector<vector<pii>> build_undirected_graph_unweighted_indexed(int n, const vector<tuple<int,int>>& edges) {
    vector<vector<pii>> g(n+1);
    for (int i = 0; i < (int)sz(edges); i++) {
        auto [a,b] = edges[i];
        g[a].push_back({b,i+1});
        g[b].push_back({a,i+1});
    }
    return g;
}

// Baut einen gerichteten Graphen ohne Gewichte
vector<vector<int>> build_directed_graph_unweighted(int n, const vector<tuple<int,int>>& edges) {
    vector<vector<int>> g(n+1);
    for (auto [a,b] : edges) {
        g[a].push_back(b);
    }
    return g;
}

// Baut einen gerichteten Graphen ohne Gewichte mit Index
vector<vector<pii>> build_directed_graph_unweighted_indexed(int n, const vector<tuple<int,int>>& edges) {
    vector<vector<pii>> g(n+1);
    for (int i = 0; i < (int)sz(edges); i++) {
        auto [a,b] = edges[i];
        g[a].push_back({b,i+1});
    }
    return g;
}

vector<int> compress(vector<int> a){
    vector<int> b=a;
    sort(all(b));
    b.erase(unique(all(b)), b.end());

    for(int &x:a)
        x = lower_bound(all(b),x)-b.begin();

    return a;
}

// ---------- Topological Sort ----------
vector<int> topo_sort(const vector<vector<int>>& g) {
    int n=(int)sz(g)-1;
    vector<int> indeg(n+1,0);
    for(int v=1;v<=n;v++) for(int u:g[v]) indeg[u]++;
    queue<int> q;
    for(int i=1;i<=n;i++) if(indeg[i]==0) q.push(i);
    vector<int> res;
    while(!q.empty()){
        int v=q.front(); q.pop();
        res.push_back(v);
        for(int u:g[v]) if(--indeg[u]==0) q.push(u);
    }
    return res;
}

void dfs_unweighted(int v, const vector<vector<int>>& g, vector<char>& visited) {
    visited[v] = 1;
    for (int u : g[v]) if (!visited[u]) dfs_unweighted(u, g, visited);
}

vector<int> bfs_unweighted(int start, const vector<vector<int>>& g) {
    int n = (int)sz(g) - 1;
    const int INF = 1e9;
    vector<int> dist(n+1, INF);
    queue<int> q;
    dist[start] = 0; q.push(start);
    while (!q.empty()) {
        int v = q.front(); q.pop();
        for (int u : g[v]) if (dist[u] == INF) {
                dist[u] = dist[v] + 1;
                q.push(u);
            }
    }
    return dist;
}

void dfs_weighted(int v, const vector<vector<pii>>& g, vector<char>& visited) {
    visited[v] = 1;
    for (auto [u, w] : g[v]) if (!visited[u]) dfs_weighted(u, g, visited);
}

vector<int> bfs01(int n, vector<vector<pair<int,int>>>& g, int s){
    deque<int> dq;
    vector<int> dist(n+1, INF);
    dist[s]=0;
    dq.push_front(s);

    while(!dq.empty()){
        int v=dq.front(); dq.pop_front();
        for(auto [u,w]:g[v]){
            if(dist[u]>dist[v]+w){
                dist[u]=dist[v]+w;
                if(w==0) dq.push_front(u);
                else dq.push_back(u);
            }
        }
    }
    return dist;
}

vector<ll> dijkstra(int start, const vector<vector<pii>>& g) {
    vector<ll> dist(sz(g), LINF);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;
    dist[start] = 0;
    pq.push({0, start});
    while (!pq.empty()) {
        auto [d, v] = pq.top(); pq.pop();
        if (d > dist[v]) continue;
        for (auto [u, w] : g[v]) {
            if (dist[u] > dist[v] + w) {
                dist[u] = dist[v] + w;
                pq.push({dist[u], u});
            }
        }
    }
    return dist;
}

// Dijkstra mit Pfadrekonstruktion
pair<vector<ll>, vector<int>> dijkstra_with_path(int start, const vector<vector<pii>>& g) {
    int n = (int)sz(g) - 1;
    vector<ll> dist(n+1, LINF);
    vector<int> parent(n+1, -1);

    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;
    dist[start] = 0;
    pq.push({0, start});

    while(!pq.empty()) {
        auto [d, v] = pq.top(); pq.pop();
        if(d > dist[v]) continue;
        for(auto [u, w] : g[v]) {
            if(dist[u] > dist[v] + w) {
                dist[u] = dist[v] + w;
                parent[u] = v;
                pq.push({dist[u], u});
            }
        }
    }
    return {dist, parent};
}

struct DSU {
    vector<int> parent, sz;

    DSU(int n) {
        parent.resize(n+1);
        sz.assign(n+1, 1);
        iota(all(parent), 0);
    }

    int find(int x) {
        if(parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if(a == b) return false;
        if(sz[a] < sz[b]) swap(a,b);
        parent[b] = a;
        sz[a] += sz[b];
        return true;
    }

    int size(int x) {
        return sz[find(x)];
    }
};

struct DSURollback {
    vector<int> parent, sz;
    vector<tuple<int,int,int>> st;
    // (child, parent, size_parent_before)

    DSURollback(int n) {
        parent.resize(n+1);
        sz.assign(n+1, 1);
        iota(all(parent), 0);
    }

    int find(int x) {
        while(parent[x] != x) x = parent[x];
        return x;
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if(a == b) {
            st.push_back({-1,-1,-1});
            return false;
        }

        if(sz[a] < sz[b]) swap(a,b);

        st.push_back({b, a, sz[a]});
        parent[b] = a;
        sz[a] += sz[b];
        return true;
    }

    void rollback() {
        auto [b, a, prev_sz] = st.back();
        st.pop_back();

        if(b == -1) return;

        sz[a] = prev_sz;
        parent[b] = b;
    }
};

struct DSUPotential {
    vector<int> parent, sz;
    vector<ll> diff; // value[x] - value[parent[x]]

    DSUPotential(int n) {
        parent.resize(n+1);
        sz.assign(n+1, 1);
        diff.assign(n+1, 0);
        iota(all(parent), 0);
    }

    pair<int,ll> find(int x) {
        if(parent[x] == x) return {x, 0};
        auto [p, d] = find(parent[x]);
        diff[x] += d;
        parent[x] = p;
        return {parent[x], diff[x]};
    }

    // a - b = w
    bool unite(int a, int b, ll w) {
        auto [ra, da] = find(a);
        auto [rb, db] = find(b);

        if(ra == rb) {
            return (da - db == w);
        }

        if(sz[ra] < sz[rb]) {
            swap(ra, rb);
            swap(da, db);
            w = -w;
        }

        parent[rb] = ra;
        diff[rb] = da - db - w;
        sz[ra] += sz[rb];
        return true;
    }

    ll get(int x) {
        return find(x).second;
    }
};

struct DSUBipartite {
    vector<int> parent, sz, parity;

    DSUBipartite(int n) {
        parent.resize(n+1);
        sz.assign(n+1,1);
        parity.assign(n+1,0);
        iota(all(parent), 0);
    }

    pair<int,int> find(int x) {
        if(parent[x] == x) return {x, 0};
        auto [p, px] = find(parent[x]);
        parity[x] ^= px;
        parent[x] = p;
        return {parent[x], parity[x]};
    }

    bool unite(int a, int b) {
        auto [ra, pa] = find(a);
        auto [rb, pb] = find(b);

        if(ra == rb) {
            return (pa ^ pb) == 1;
        }

        if(sz[ra] < sz[rb]) {
            swap(ra, rb);
            swap(pa, pb);
        }

        parent[rb] = ra;
        parity[rb] = pa ^ pb ^ 1;
        sz[ra] += sz[rb];
        return true;
    }
};

struct DSUXor {
    vector<int> parent, sz;
    vector<int> xr; // xor to parent

    DSUXor(int n) {
        parent.resize(n+1);
        sz.assign(n+1,1);
        xr.assign(n+1,0);
        iota(all(parent),0);
    }

    pair<int,int> find(int x) {
        if(parent[x] == x) return {x, 0};
        auto [p, val] = find(parent[x]);
        xr[x] ^= val;
        parent[x] = p;
        return {parent[x], xr[x]};
    }

    // a xor b = w
    bool unite(int a, int b, int w) {
        auto [ra, xa] = find(a);
        auto [rb, xb] = find(b);

        if(ra == rb) {
            return (xa ^ xb) == w;
        }

        if(sz[ra] < sz[rb]) {
            swap(ra, rb);
            swap(xa, xb);
        }

        parent[rb] = ra;
        xr[rb] = xa ^ xb ^ w;
        sz[ra] += sz[rb];
        return true;
    }
};

struct DSUSnapshot {
    vector<int> parent, sz;
    vector<tuple<int,int,int>> hist;

    DSUSnapshot(int n) {
        parent.resize(n+1);
        sz.assign(n+1,1);
        iota(all(parent),0);
    }

    int find(int x) {
        while(parent[x] != x) x = parent[x];
        return x;
    }

    void snapshot() {
        hist.push_back({-1,-1,-1});
    }

    void unite(int a,int b) {
        a = find(a);
        b = find(b);
        if(a == b) {
            hist.push_back({-2,-2,-2});
            return;
        }
        if(sz[a] < sz[b]) swap(a,b);

        hist.push_back({b,a,sz[a]});
        parent[b] = a;
        sz[a] += sz[b];
    }

    void rollback() {
        while(!hist.empty()) {
            auto [b,a,szA] = hist.back();
            hist.pop_back();

            if(b == -1) break;
            if(b == -2) continue;

            sz[a] = szA;
            parent[b] = b;
        }
    }
};

struct ModInt {
    int v;
    ModInt(long long _v=0){ v=int(_v%MOD); if(v<0) v+=MOD; }

    ModInt operator+(const ModInt& o) const { return v+o.v; }
    ModInt operator*(const ModInt& o) const { return (long long)v*o.v % MOD; }
};

struct SparseTable {
    vector<vector<ll>> st;
    vector<int> log;

    SparseTable(vector<ll>& a){
        int n=sz(a);
        log.resize(n+1);
        for(int i=2;i<=n;i++) log[i]=log[i/2]+1;

        st.assign(log[n]+1, vector<ll>(n));
        st[0]=a;

        for(int k=1;k<=log[n];k++)
            for(int i=0;i+(1<<k)<=n;i++)
                st[k][i]=min(st[k-1][i], st[k-1][i+(1<<(k-1))]);
    }

    ll query(int l,int r){
        int k=log[r-l+1];
        return min(st[k][l], st[k][r-(1<<k)+1]);
    }
};

// Dijkstra mit Kantenindizes für kürzesten Wegebaum
pair<vector<ll>, vector<int>> dijkstra_with_edges(int start, const vector<vector<tuple<int,int,int>>>& g, const vector<tuple<int,int,int>>& edges) {
    int n = (int)sz(g) - 1;
    vector<ll> dist(n+1, LINF);
    vector<int> chosen_edge(n+1, -1);

    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<>> pq;
    dist[start] = 0;
    pq.push({0,start});

    while (!pq.empty()) {
        auto [d,v] = pq.top(); pq.pop();
        if (d > dist[v]) continue;

        for (auto [u,w,idx] : g[v]) {
            if (dist[u] > dist[v] + w) {
                dist[u] = dist[v] + w;
                chosen_edge[u] = idx;
                pq.push({dist[u], u});
            } else if (dist[u] == dist[v] + w) {
                //gleiche Distanz, aber kleinere Kante bevorzugen
                if (chosen_edge[u] == -1) chosen_edge[u] = idx;
                else {
                    auto [oa,ob,ow] = edges[chosen_edge[u]-1];
                    if (w < ow) chosen_edge[u] = idx;
                }
            }
        }
    }
    return {dist, chosen_edge};
}

// Rekonstruiert den Pfad von start bis ziel
vector<int> reconstruct_path(int target, const vector<int>& parent) {
    vector<int> path;
    for (int cur = target; cur != -1; cur = parent[cur]) path.push_back(cur);
    reverse(all(path));
    return path;
}

// ---------- ZahlenSUMME ----------
int digit_sum(int x) {
    int s = 0;
    while(x > 0) {
        s += x % 10;
        x /= 10;
    }
    return s;
}

// ---------- ArrayProdukt ----------
template<typename T>
ll array_product(const vector<T>& a) {
    ll p = 1;
    for(const auto& x : a) p *= x;
    return p;
}

// ---------- ArrayProdukt mit mod ----------
template<typename T>
ll product_array_mod(const vector<T>& a, ll mod) {
    ll p = 1;
    for (const auto& x : a) {
        p = (p * (x % mod)) % mod;
    }
    return p;
}

// ---------- SCC (Kosaraju) ----------
struct SCC {
    int n;
    vector<vector<int>> g, gt;
    vector<char> used;
    vector<int> order, comp;

    SCC(int n_, const vector<pii>& edges) { init(n_, edges); }

    void init(int n_, const vector<pii>& edges) {
        n = n_;
        g.assign(n+1, {});
        gt.assign(n+1, {});
        used.assign(n+1, 0);
        order.clear(); comp.clear();
        for (auto [u,v] : edges) {
            g[u].push_back(v);
            gt[v].push_back(u);
        }
    }
    void dfs1(int v){ used[v]=1; for(int u:g[v]) if(!used[u]) dfs1(u); order.push_back(v); }
    void dfs2(int v){ used[v]=1; comp.push_back(v); for(int u:gt[v]) if(!used[u]) dfs2(u); }

    vector<vector<int>> get_scc(){
        fill(all(used),0); order.clear();
        for(int v=1;v<=n;v++) if(!used[v]) dfs1(v);
        fill(all(used),0);
        vector<vector<int>> sccs;
        for(int i=(int)sz(order)-1;i>=0;i--){
            int v=order[i];
            if(!used[v]){ comp.clear(); dfs2(v); sccs.push_back(comp); }
        }
        return sccs;
    }
};

// Zählt die Anzahl der Pfade von 1 zu allen Knoten.
// cap = -1 -> exakte Anzahl (falls endlich)
// cap > 0  -> Pfade werden bis cap gezählt, alles darüber wird auf cap gesetzt
// start = 1 bis <= n
vector<ll> count_paths_from_start(int n, const vector<tuple<int,int>>& edges, int start = 1, ll cap = -1) {
    // Graph
    auto g = build_directed_graph_unweighted(n, edges);

    // Erreichbarkeit vom Start
    vector<char> reachable(n+1, 0);
    dfs_unweighted(start, g, reachable);

    // SCC
    vector<pii> edgeList;
    edgeList.reserve(sz(edges));
    for (auto [a,b] : edges) edgeList.push_back({a,b});
    SCC scc(n, edgeList);
    auto comps = scc.get_scc();

    // size>1 oder self-loop
    vector<char> in_cyclic_scc(n+1, 0);
    for (auto &comp : comps) {
        if (sz(comp) > 1) {
            for (int v : comp) in_cyclic_scc[v] = 1;
        }
    }
    for (auto [a,b] : edges) if (a == b) in_cyclic_scc[a] = 1;

    // Unendlich
    queue<int> q;
    vector<char> infmark(n+1, 0);
    for (int v = 1; v <= n; v++) {
        if (in_cyclic_scc[v] && reachable[v]) {
            q.push(v);
            infmark[v] = 1;
        }
    }
    while (!q.empty()) {
        int v = q.front(); q.pop();
        for (int u : g[v]) if (!infmark[u]) {
                infmark[u] = 1;
                q.push(u);
            }
    }

    // Echte Pfade
    vector<ll> ways(n+1, 0);
    ways[start] = 1;

    auto order = topo_sort(g);
    for (int v : order) {
        if (!reachable[v] || infmark[v]) continue;  // nur finite, erreichbare Knoten
        for (int u : g[v]) {
            if (!reachable[u] || infmark[u]) continue;
            if (ways[v]) {
                ll add = ways[v];
                if (cap != -1) ways[u] = min(cap, ways[u] + add);
                else ways[u] += add;
            }
        }
    }

    // Ergebnisse
    vector<ll> res(n+1, 0);
    for (int v = 1; v <= n; v++) {
        if (!reachable[v]) res[v] = 0;
        else if (infmark[v]) res[v] = -1;
        else res[v] = ways[v];
    }
    return res;
}

// ---------- Bridges (Tarjan) ----------
struct Bridges {
    int n, timer;
    vector<vector<int>> g;
    vector<int> tin, low;
    vector<char> visited;
    vector<pii> bridges;

    Bridges(int n_, const vector<pii>& edges) { init(n_, edges); }

    void init(int n_, const vector<pii>& edges) {
        n = n_;
        g.assign(n+1, {});
        tin.assign(n+1, 0);
        low.assign(n+1, 0);
        visited.assign(n+1, 0);
        bridges.clear(); timer = 0;
        for (auto [u,v] : edges) {
            g[u].push_back(v);
            g[v].push_back(u);
        }
    }

    void dfs(int v,int p=-1){
        visited[v]=1; tin[v]=low[v]=++timer;
        for(int u:g[v]){
            if(u==p) continue;
            if(visited[u]) low[v]=min(low[v],tin[u]);
            else { dfs(u,v); low[v]=min(low[v],low[u]); if(low[u]>tin[v]) bridges.push_back({v,u}); }
        }
    }
};

// ---------- Centroid ----------
struct CentroidDecomposition {
    int n, D;
    vector<vector<int>> &g;
    vector<int> sz;
    vector<bool> dead;
    ll ans = 0;

    CentroidDecomposition(int n_, int D_, vector<vector<int>> &g_)
            : n(n_), D(D_), g(g_) {
        sz.assign(n + 1, 0);
        dead.assign(n + 1, false);
    }

    void dfs_size(int v, int p) {
        if (dead[v]) return;
        sz[v] = 1;
        for (int u: g[v]) {
            if (u == p || dead[u]) continue;
            dfs_size(u, v);
            sz[v] += sz[u];
        }
    }

    int find_centroid(int v, int p, int tot) {
        for (int u: g[v]) {
            if (u == p || dead[u]) continue;
            if (sz[u] > tot / 2)
                return find_centroid(u, v, tot);
        }
        return v;
    }

    void dfs_collect(int v, int p, int dist, vector<int> &vec) {
        if (dead[v]) return;
        if (dist > D) return;
        vec.push_back(dist);
        for (int u: g[v]) {
            if (u == p || dead[u]) continue;
            dfs_collect(u, v, dist + 1, vec);
        }
    }

    void solve_centroid(int c) {
        vector<int> freq(D + 1, 0);
        freq[0] = 1;

        for (int u : g[c]) {
            if (dead[u]) continue;

            vector<int> tmp;
            dfs_collect(u, c, 1, tmp);

            for (int x : tmp) {
                if (x <= D) {
                    ans += freq[D - x];
                }
            }

            for (int x : tmp) {
                if (x <= D) {
                    freq[x]++;
                }
            }
        }
    }

    void decompose(int v) {
        dfs_size(v, -1);
        int c = find_centroid(v, -1, sz[v]);

        solve_centroid(c);
        dead[c] = true;

        for (int u : g[c]) {
            if (!dead[u]) {
                decompose(u);
            }
        }
    }

    ll get_answer() {
        return ans;
    }
};


// ---------- Bipartite Check ----------
bool bipartite_dfs(const vector<vector<int>>& g){
    int n=(int)sz(g)-1;
    vector<int> color(n+1,-1);
    function<bool(int,int)> dfs=[&](int v,int c){
        color[v]=c;
        for(int u:g[v]){
            if(color[u]==-1){ if(!dfs(u,c^1)) return false; }
            else if(color[u]==c) return false;
        }
        return true;
    };
    for(int i=1;i<=n;i++) if(color[i]==-1) if(!dfs(i,0)) return false;
    return true;
}

// ---------- normal-array-sum ----------
template<typename T>
ll array_sum(const vector<T>& a) {
    ll sum=0;
    for(ll i=0;i<sz(a);i++) {
        sum+=a[i];
    }
    return sum;
}

// ----------- even-array-sum ------------
template<typename T>
ll array_sum_even(const vector<T>& a) {
    ll sum=0;
    for(ll i=0;i<sz(a);i+=2) {
        sum+=a[i];
    }
    return sum;
}

// ----------- odd-array-sum ------------
template<typename T>
ll array_sum_odd(const vector<T>& a) {
    ll sum=0;
    for(ll i=1;i<sz(a);i+=2) {
        sum+=a[i];
    }
    return sum;
}

// ---------- Prefix-Sums ----------
vector<ll> prefix_sum(const vector<int>& a){
    int n=sz(a);
    vector<ll> pref(n+1,0);
    for(int i=0;i<n;i++) pref[i+1]=pref[i]+a[i];
    return pref;
}
vector<ll> prefix_sum_1based(const vector<int>& a) {
    int n = sz(a);
    vector<ll> pref(n, 0);
    for(int i = 1; i < n; i++) pref[i] = pref[i-1] + a[i];
    return pref;
}

// ---------- Kadane MAX PART SUM----------
template<typename T>
ll kadane(const vector<T>& a){
    ll best=-LINF,cur=0;
    for(ll x:a){
        cur=max<ll>(x,cur+x);
        best=max(best,cur);
    }
    return best;
}
template<typename T>
ll kadane_positive(const vector<T>& a){
    ll best=0,cur=0;
    for(ll x:a){
        cur=max<ll>(0LL,cur+x);
        best=max(best,cur);
    }
    return best;
}

// ---------- LCA ----------
struct LCA {
    int n, LOG;
    vector<vector<int>> up;
    vector<int> depth;
    vector<vector<int>> tree;

    LCA(int n): n(n){
        LOG = 20;
        up.assign(n+1, vector<int>(LOG));
        depth.assign(n+1,0);
        tree.assign(n+1,{});
    }

    void add(int u,int v){
        tree[u].push_back(v);
        tree[v].push_back(u);
    }

    void dfs(int v,int p){
        up[v][0]=p;
        for(int i=1;i<LOG;i++)
            up[v][i]=up[up[v][i-1]][i-1];

        for(int u:tree[v]){
            if(u==p) continue;
            depth[u]=depth[v]+1;
            dfs(u,v);
        }
    }

    int lift(int v,int d){
        for(int i=0;i<LOG;i++)
            if(d&(1<<i)) v=up[v][i];
        return v;
    }

    int lca(int a,int b){
        if(depth[a]<depth[b]) swap(a,b);
        a=lift(a,depth[a]-depth[b]);
        if(a==b) return a;

        for(int i=LOG-1;i>=0;i--){
            if(up[a][i]!=up[b][i]){
                a=up[a][i];
                b=up[b][i];
            }
        }
        return up[a][0];
    }
};


// ---------- Sieve ----------
vector<char> sieve_primes(int maxN) {
    vector<char> is_prime(maxN+1,true);
    if(maxN>=0) is_prime[0]=false;
    if(maxN>=1) is_prime[1]=false;
    for(int p=2;p*p<=maxN;p++) if(is_prime[p]) for(int q=p*p;q<=maxN;q+=p) is_prime[q]=false;
    return is_prime;
}

// ---------- Fenwick (BIT) ----------
struct BIT {
    int n;
    vector<ll> f;

    // Konstruktor mit optionalem Array
    BIT(int n_=0, const vector<ll>& a = {}) { init(n_, a); }

    void init(int n_, const vector<ll>& a = {}) {
        n = n_;
        f.assign(n+2, 0);
        if (!a.empty()) {
            for (int i = 0; i < n; i++) add(i+1, a[i]);
        }
    }

    void add(int i, ll v) {
        for (; i <= n; i += i & -i) f[i] += v;
    }

    ll sum(int i) const {
        ll s = 0;
        for (; i > 0; i -= i & -i) s += f[i];
        return s;
    }

    ll range(int l, int r) const {
        return sum(r) - sum(l-1);
    }
};


// ---------- Fenwick ----------
struct FenwickTree {
    int n;
    vector<int> bit;

    FenwickTree(int n_=0, const vector<int>& a = {}) { init(n_, a); }

    void init(int n_, const vector<int>& a = {}) {
        n = n_;
        bit.assign(n+1, 0);
        if (!a.empty()) {
            for (int i = 0; i < n; i++) add(i+1, a[i]);
        }
    }

    void add(int i, int val) {
        for (; i <= n; i += i & -i) {
            int x = bit[i] + val;
            if (x >= INF) x -= INF;
            bit[i] = x;
        }
    }

    int sum(int i) const {
        int res = 0;
        for (; i > 0; i -= i & -i) {
            res += bit[i];
            if (res >= INF) res -= INF;
        }
        return res;
    }

    int range(int l, int r) const {
        int s = sum(r) - sum(l-1);
        if (s < 0) s += INF;
        return s;
    }
};


// ---------- Binary Lifting für Fenwick-Inversion ----------
struct FenwickInverter {
    int n;
    vector< function<vector<int>(const vector<int>&)> > transforms;

    FenwickInverter(int n_) : n(n_) {}

    static vector<int> invert_once(const vector<int>& b) {
        int n = (int)sz(b);
        vector<int> a(n+1,0), pref(n+1,0);
        int pk=0;
        for(int k=1;k<=n;k++){
            int lb = k & -k;
            int start = k - lb + 1;
            int sum_known = pk - pref[start-1];
            if(sum_known<0) sum_known+=INF;
            int ak = b[k-1] - sum_known;
            ak%=MOD; if(ak<0) ak+=INF;
            a[k]=ak;
            pk+=ak; if(pk>=INF) pk-=INF;
            pref[k]=pk;
        }
        return vector<int>(a.begin()+1,a.end());
    }

    void build(ll k) {
        transforms.clear();
        transforms.push_back(invert_once);
        int maxp = 63 - __builtin_clzll(k);
        for(int p=1;p<=maxp;p++){
            auto prev = transforms[p-1];
            transforms.push_back([prev](const vector<int>& x){
                return prev(prev(x));
            });
        }
    }

    vector<int> invert(const vector<int>& b, ll k) {
        build(k);
        vector<int> cur = b;
        for(int p=0; k>0; p++, k>>=1) {
            if(k & 1LL) {
                cur = transforms[p](cur);
            }
        }
        return cur;
    }
};

// SAM-TEMPLATE: suffix_automaton
// Zweck: Suffix Automaton (SAM) für lowercase-Strings. st[i].cnt = Anzahl Endpos (Vorkommen).
struct SuffixAutomaton {
    struct State {
        int next[26];
        int link;
        int len;
        int cnt;
        State() { fill(next, next+26, -1); link = -1; len = 0; cnt = 0; }
    };
    vector<State> st;
    int last;
    SuffixAutomaton(int reserve = 0) {
        st.clear();
        st.reserve(max(2, reserve*2));
        st.push_back(State());
        last = 0;
    }
    void reset(int reserve = 0) {
        st.clear();
        st.reserve(max(2, reserve*2));
        st.push_back(State());
        last = 0;
    }
    void extend(char ch) {
        int c = ch - 'a';
        int cur = (int)sz(st);
        st.push_back(State());
        st[cur].len = st[last].len + 1;
        st[cur].cnt = 1;
        int p = last;
        while (p != -1 && st[p].next[c] == -1) {
            st[p].next[c] = cur;
            p = st[p].link;
        }
        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = (int)sz(st);
                st.push_back(st[q]);
                st[clone].len = st[p].len + 1;
                st[clone].cnt = 0;
                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }
    // propagate counts along suffix links and return maximum cnt among states
    int propagate_and_max() {
        int sz = (int)sz(st);
        int maxLen = 0;
        for (int i = 0; i < sz; ++i) maxLen = max(maxLen, st[i].len);
        vector<int> cntLen(maxLen+1, 0);
        for (int i = 0; i < sz; ++i) cntLen[st[i].len]++;
        for (int i = 1; i <= maxLen; ++i) cntLen[i] += cntLen[i-1];
        vector<int> order(sz);
        for (int i = sz-1; i >= 0; --i) order[--cntLen[st[i].len]] = i;
        int best = 0;
        for (int idx = sz-1; idx > 0; --idx) {
            int v = order[idx];
            int p = st[v].link;
            if (p != -1) st[p].cnt += st[v].cnt;
            best = max(best, st[v].cnt);
        }
        best = max(best, st[0].cnt);
        return best;
    }
};

// ---------- SegTree für schnelle l-r Updates ----------
struct SegTree{
    int n;
    vector<ll> t;

    SegTree(int n){
        this->n=n;
        t.assign(2*n,0);
    }

    void set(int i,ll v){
        for(t[i+=n]=v;i>1;i>>=1)
            t[i>>1]=t[i]+t[i^1];
    }

    ll query(int l,int r){
        ll res=0;
        for(l+=n,r+=n;l<r;l>>=1,r>>=1){
            if(l&1) res+=t[l++];
            if(r&1) res+=t[--r];
        }
        return res;
    }
};

    // DP-KNAPSACK: knapsack_01_value
    // Zweck: allgemeiner 0/1-Knapsack (Gewicht + Wert). Gibt maximalen Wert für Kapazität W zurück.
    int knapsack_01_value(const vector<int>& wt, const vector<int>& val, int W) {
       int n = (int)sz(wt);
       vector<int> dp; // dp[w] = max value achievable with capacity w
       dp_1d_template<int>(n, dp,
                            [&](vector<int>& dp_init){
                                dp_init.assign(W+1, -INF);
                                dp_init[0] = 0;
                            },
                            [&](int i, vector<int>& dp_step){
                                for (int w = W; w >= wt[i]; --w) {
                                    if (dp_step[w - wt[i]] > -INF)
                                        dp_step[w] = max(dp_step[w], dp_step[w - wt[i]] + val[i]);
                                }
                            }
        );
        int best = 0;
        for (int w = 0; w <= W; ++w) if (dp[w] > best) best = dp[w];
        return best;
    }


// Floyd-Warshall für All-Pairs Shortest Paths
    vector<vector<ll>> floyd_warshall(int n, const vector<vector<ll>>& mat) {
        vector<vector<ll>> dist = mat;
        for (int k=1;k<=n;k++) {
            for (int i=1;i<=n;i++) {
                for (int j=1;j<=n;j++) {
                    if (dist[i][k] < LINF && dist[k][j] < LINF)
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
        return dist;
    }

    // LCS Länge für zwei Strings
    int lcs_length(const string& a, const string& b) {
        int n = (int)sz(a), m = (int)sz(b);
        vector<vector<int>> dp(n+1, vector<int>(m+1, 0));
        for (int i=1;i<=n;i++) {
            for (int j=1;j<=m;j++) {
                if (a[i-1] == b[j-1]) dp[i][j] = dp[i-1][j-1] + 1;
                else dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
            }
        }
        return dp[n][m];
    }

    // Berechnet minimale Kosten für Matrix Chain Multiplication
    ll matrix_chain_multiplication(const vector<int>& d) {
        int n = (int)sz(d) - 1;
        vector<vector<ll>> dp(n+1, vector<ll>(n+1, 0));
        for (int len = 2; len <= n; len++) {
            for (int i = 1; i+len-1 <= n; i++) {
                int j = i+len-1;
                dp[i][j] = LINF;
                for (int k = i; k < j; k++) {
                    dp[i][j] = min(dp[i][j], dp[i][k] + dp[k+1][j] + 1LL*d[i-1]*d[k]*d[j]);
                }
            }
        }
        return dp[1][n];
    }

    //Cluster Sum MOD 1000000007
    ll cluster_sum(const vector<ll>& a, int n) {
        ll mod2 = 1000000007;
        ll sum;
        //O(n) worst case lel
        for (int i = 0; i < n; i++) {
            ll l = i + 1;
            ll r = n - i;
            sum = (sum + ((a[i] % mod2) * (l % mod2) % mod2 * (r % mod2) % mod2)) % mod2;
        }
        return sum;
    }

    bool isPrime(int p) {
        if(p<2) {
            return false;
        }
        if(p%2==0) return p==2;
        for(int i = 3;i*i <=p;i+=2) {
            if(p%i==0) {
                return false;
            }
        }
        return true;
    }

    //greatest common substring divisor
    ll gsd(string n) {
        if(sz(n)<2) return n[0]-'0';
        else {
            ll i=0;
            for(char c:n) {
                ll j=c-'0';
                i=gcd(i,j);
            }
            return i;
        }
    }


// Berechnet lps / pi für Pattern t (0-basiert). Rückgabe: vector<int> der Länge m.
vector<int> build_lps(const string &t) {
    int m = sz(t);
    vector<int> lps(m, 0);
    for (int i = 1, j = 0; i < m; ) {
        if(t[i] == t[j]) {
            lps[i++] = ++j;
        } else if(j) {
            j = lps[j-1];
        } else {
            lps[i++] = 0;
        }
    }
    return lps;
}

// ---------- Z-Funktion ----------
// z[i] = Länge des längsten Präfixes von s,
// das auch mit dem Suffix ab Position i übereinstimmt.
//
// Beispiel:
// s = "ababa"
// z = [0,0,3,0,1]
//
// Erklärung:
// z[2] = 3, weil:
// s      = "ababa"
// s[2..] = "aba"
// längstes gemeinsames Präfix = "aba" -> Länge 3
//
// Laufzeit: O(n)
//
// Häufige Anwendungen:
// - String Matching
// - Overlap-Prüfungen
// - Präfix/Suffix-Vergleiche
// - Pattern-Checks
vector<int> z_function(string s){
    int n=sz(s);
    vector<int> z(n);
    for(int i=1,l=0,r=0;i<n;i++){
        if(i<=r) z[i]=min(r-i+1,z[i-l]);
        while(i+z[i]<n && s[z[i]]==s[i+z[i]]) z[i]++;
        if(i+z[i]-1>r) l=i,r=i+z[i]-1;
    }
    return z;
}

// kmp_occurrences(s, t, lps, one_based)
// one_based == true  -> liefert 1-basierte Startpositionen
// one_based == false -> liefert 0-basierte Startpositionen
vector<int> kmp_occurrences(const string &s, const string &t, const vector<int> &lps, bool one_based = true) {
    int n = (int)sz(s), m = (int)sz(t);
    vector<int> occ;
    if(m > n) return occ;
    for(int i = 0, j = 0; i < n; ++i) {
        while(j > 0 && s[i] != t[j]) j = lps[j-1];
        if(s[i] == t[j]) ++j;
        if(j == m) {
            int start = i - m + 1;
            occ.push_back(one_based ? start + 1 : start);
            j = lps[j-1];
        }
    }
    return occ;
}


// build_e_from_occ(n, m, occ, one_based)
// Wenn one_based==true: occ enthält 1-basierte Starts, Rückgabe e ist 1..n (e[0] unused)
// Wenn one_based==false: occ enthält 0-basierte Starts, Rückgabe e ist 0..n-1 (sz(e) == n)
vector<int> build_e_from_occ(int n, int m, const vector<int> &occ, bool one_based = true) {
    if(!one_based) {
        vector<int> e(n, -1);
        if (occ.empty()) return e;
        int ptr = (int)sz(occ) - 1;
        int nextStart = INT_MAX;
        for(int i = n-1; i >= 0; --i) {
            while(ptr >= 0 && occ[ptr] == i) {
                nextStart = i;
                --ptr;
            }
            if(nextStart!=INT_MAX) e[i]=nextStart+m-1;
            else {e[i] = -1;}
        }
        return e;
    } else {
        vector<int> e(n + 2, -1);
        if (occ.empty()) return e;
        int ptr = (int)sz(occ)-1;
        int nextStart = INT_MAX;
        for(int i=n;i>=1;--i) {
            while(ptr>=0 && occ[ptr]==i) {
                nextStart = i;
                --ptr;
            }
            if(nextStart!=INT_MAX) e[i]=nextStart+m-1;
            else {e[i] = -1;}
        }
        return e;
    }
}


// suffix_dp_count(n, e, mod, one_based)
// one_based==true: e is size n+2, valid indices 1..n
// one_based==false: e is size n, valid indices 0..n-1
// Rückgabe: Anzahl gültiger Auswahlen (mind. 1 Intervall) modulo mod
ll suffix_dp_count(int n, const vector<int> &e, ll mod, bool one_based = true) {
    if(!one_based) {
        vector<ll> F(n+1,0), Suf(n+2,0);
        F[n]= 1;
        Suf[n] = 1;
        Suf[n+1] = 0;
        for(int i=n-1;i>=0;--i) {
            ll val = F[i+1];
            if(e[i]!=-1 && e[i]<=n-1) {
                val += Suf[e[i]+1];
            }
            val%=mod;
            F[i]=val;
            Suf[i]=(F[i]+Suf[i+1])%mod;
        }
        ll ans=(F[0]-1+mod)%mod;
        return ans;
    } else {
        vector<ll> F(n+3,0), Suf(n+4,0);
        F[n+1]=1;
        Suf[n+1]=1;
        Suf[n+2]=0;
        for(int i=n;i>=1;--i) {
            ll val=F[i+1];
            if (e[i]!=-1 && e[i]<=n) {
                val += Suf[e[i]+1];
            }
            val%=mod;
            F[i]=val;
            Suf[i]=(F[i] + Suf[i + 1]) % mod;
        }
        ll ans=(F[1]-1+mod)%mod;
        return ans;
    }
}

// Liefert für jede Startposition i in s die erste Startposition p >= i,
// an der t in s beginnt. Falls kein Vorkommen mehr existiert, ist next[i] = -1.
// Rückgabe: vector<int> next mit Länge n = sz(s), 0-basiert.
// Laufzeit: O(n + m) mit KMP (n = |s|, m = |t|).
vector<int> first_occurrence_from(const string &s, const string &t) {
    int n =(int)sz(s), m=(int)sz(t);
    vector<int> occpos;
    auto lps = build_lps(t);
    for (int i=0,j=0;i<n;++i) {
        while(j>0 && s[i]!=t[j]) j=lps[j-1];
        if(s[i]==t[j]) ++j;
        if(j==m) {
            occpos.push_back(i-m+1);
            j = lps[j-1];
        }
    }
    vector<int> next(n,-1);
    int p=0;
    for(int i=0;i<n;++i) {
        while(p<(int)sz(occpos) && occpos[p]<i) ++p;
        if(p<(int)sz(occpos)) next[i]=occpos[p];
        else {next[i]=-1;}
    }
    return next;
}


int main() {
    fastio;
    int schleife =1;
    cin >> schleife;
    while(schleife--) {
        
    }
    /*
    Create a text string, which is used to output the text file
    string myText;
    // Read from the text file
    ifstream MyReadFile("filename.txt");
    // Use a while loop together with the getline() function to read the file line by line
    while (getline (MyReadFile, myText)) {
        
    }
    */
    return 0;
}