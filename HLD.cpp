
// HLD created by adnanahmad
function<ll(ll, ll)> F = [](ll a, ll b)
{ return a + b; };
ll Ne = 0LL;

struct SegmentTree
{
    ll n;
    vector<ll> tree;

    SegmentTree(vector<ll> &a)
    {
        n = a.size();
        tree.assign(4 * n, Ne);
        build(a, 1, 0, n - 1);
    }

    void build(const vector<ll> &a, ll v, ll tl, ll tr)
    {
        if (tl == tr)
        {
            tree[v] = a[tl];
        }
        else
        {
            ll tm = (tl + tr) / 2;
            build(a, v * 2, tl, tm);
            build(a, v * 2 + 1, tm + 1, tr);
            tree[v] = F(tree[v * 2], tree[v * 2 + 1]);
        }
    }
    void upd(ll v, ll tl, ll tr, ll ind, ll val)
    {
        if (tl == tr)
        {
            tree[v] = val;
        }
        else
        {
            ll tm = (tl + tr) / 2;
            if (ind <= tm)
                upd(v * 2, tl, tm, ind, val);
            else
                upd(v * 2 + 1, tm + 1, tr, ind, val);
            tree[v] = F(tree[v * 2], tree[v * 2 + 1]);
        }
    }

    void upd(ll ind, ll val)
    {
        upd(1, 0, n - 1, ind, val);
    }

    ll query(ll v, ll tl, ll tr, ll l, ll r)
    {
        if (l > r)
            return Ne;
        if (l == tl && r == tr)
            return tree[v];
        ll tm = (tl + tr) / 2;
        return F(
            query(v * 2, tl, tm, l, min(r, tm)),
            query(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r));
    }

    ll query(ll l, ll r)
    {
        return query(1, 0, n - 1, l, r);
    }
};

struct HLD
{
    ll n, timer = 0;
    vector<vector<ll>> adj;

    vector<ll> par, dep, sz, heavy;
    vector<ll> head, pos, val;
    SegmentTree *st;

    HLD(vector<vector<ll>> &_adj, vector<ll> &arr)
    {
        adj = _adj;
        n = adj.size();

        par.assign(n, -1);
        dep.assign(n, 0);
        sz.assign(n, 1);
        heavy.assign(n, -1);
        head.assign(n, 0);
        pos.assign(n, 0);
        val = arr;

        dfs(0, -1);
        decompose(0, 0);

        vector<ll> b(n);
        for (ll i = 0; i < n; i++)
            b[pos[i]] = val[i];

        st = new SegmentTree(b);
    }

    void dfs(ll u, ll p)
    {
        par[u] = p;
        ll mx = 0;

        for (ll v : adj[u])
        {
            if (v == p)
                continue;

            dep[v] = dep[u] + 1;
            dfs(v, u);
            sz[u] += sz[v];

            if (sz[v] > mx)
            {
                mx = sz[v];
                heavy[u] = v;
            }
        }
    }

    void decompose(ll u, ll h)
    {
        head[u] = h;
        pos[u] = timer++;

        if (heavy[u] != -1)
            decompose(heavy[u], h);

        for (ll v : adj[u])
        {
            if (v == par[u] || v == heavy[u])
                continue;

            decompose(v, v);
        }
    }

    void upd(ll u, ll x)
    {
        val[u] = x;
        st->upd(pos[u], x);
    }
    // query on path of u to v
    ll query(ll u, ll v)
    {
        ll ans = Ne;

        while (head[u] != head[v])
        {
            if (dep[head[u]] < dep[head[v]])
                swap(u, v);

            ans = F(ans, st->query(pos[head[u]], pos[u]));

            u = par[head[u]];
        }

        if (dep[u] > dep[v])
            swap(u, v);

        ans = F(ans, st->query(pos[u], pos[v]));

        return ans;
    }

    ll subtree_query(ll u)
    {
        return st->query(pos[u], pos[u] + sz[u] - 1);
    }
};
