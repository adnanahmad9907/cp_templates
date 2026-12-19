// HLD created by adnanahmad

struct LazySegmentTree
{
    ll n;
    vector<ll> tree, lazy;

    LazySegmentTree(vector<ll> &a)
    {
        n = a.size();
        tree.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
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
            tree[v] = tree[v * 2] + tree[v * 2 + 1];
        }
    }

    void apply(ll v, ll tl, ll tr, ll val)
    {
        tree[v] += (tr - tl + 1) * val;
        lazy[v] += val;
    }

    void push(ll v, ll tl, ll tr)
    {
        if (lazy[v] == 0 || tl == tr)
            return;

        ll tm = (tl + tr) / 2;

        apply(v * 2, tl, tm, lazy[v]);
        apply(v * 2 + 1, tm + 1, tr, lazy[v]);

        lazy[v] = 0;
    }

    void upd(ll v, ll tl, ll tr, ll l, ll r, ll val)
    {
        if (l > r)
            return;

        if (l == tl && r == tr)
        {
            apply(v, tl, tr, val);
            return;
        }

        push(v, tl, tr);

        ll tm = (tl + tr) / 2;

        upd(v * 2, tl, tm, l, min(r, tm), val);
        upd(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r, val);

        tree[v] = tree[v * 2] + tree[v * 2 + 1];
    }

    void upd(ll l, ll r, ll val)
    {
        upd(1, 0, n - 1, l, r, val);
    }

    ll query(ll v, ll tl, ll tr, ll l, ll r)
    {
        if (l > r)
            return 0;

        if (l == tl && r == tr)
            return tree[v];

        push(v, tl, tr);

        ll tm = (tl + tr) / 2;

        return query(v * 2, tl, tm, l, min(r, tm)) +
               query(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r);
    }

    ll query(ll l, ll r)
    {
        return query(1, 0, n - 1, l, r);
    }

    // Point assignment
    void set_val(ll v, ll tl, ll tr, ll ind, ll val)
    {
        if (tl == tr)
        {
            tree[v] = val;
            lazy[v] = 0;
            return;
        }

        push(v, tl, tr);

        ll tm = (tl + tr) / 2;

        if (ind <= tm)
            set_val(v * 2, tl, tm, ind, val);
        else
            set_val(v * 2 + 1, tm + 1, tr, ind, val);

        tree[v] = tree[v * 2] + tree[v * 2 + 1];
    }

    void upd(ll ind, ll val)
    {
        set_val(1, 0, n - 1, ind, val);
    }
};

struct HLD
{
    ll n, timer = 0;
    vector<vector<ll>> adj;

    vector<ll> par, dep, sz, heavy;
    vector<ll> head, pos, val;

    LazySegmentTree *st;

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

        st = new LazySegmentTree(b);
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

    // Point assignment
    void upd(ll u, ll x)
    {
        val[u] = x;
        st->upd(pos[u], x);
    }

    // Add x to all vertices on path u -> v
    void upd_path(ll u, ll v, ll x)
    {
        while (head[u] != head[v])
        {
            if (dep[head[u]] < dep[head[v]])
                swap(u, v);

            st->upd(pos[head[u]], pos[u], x);

            u = par[head[u]];
        }

        if (dep[u] > dep[v])
            swap(u, v);

        st->upd(pos[u], pos[v], x);
    }

    // Sum on path u -> v
    ll query(ll u, ll v)
    {
        ll ans = 0;

        while (head[u] != head[v])
        {
            if (dep[head[u]] < dep[head[v]])
                swap(u, v);

            ans += st->query(pos[head[u]], pos[u]);

            u = par[head[u]];
        }

        if (dep[u] > dep[v])
            swap(u, v);

        ans += st->query(pos[u], pos[v]);

        return ans;
    }

    // Add x to all vertices in subtree of u
    void upd_subtree(ll u, ll x)
    {
        st->upd(pos[u], pos[u] + sz[u] - 1, x);
    }

    // Sum of subtree of u
    ll subtree_query(ll u)
    {
        return st->query(pos[u], pos[u] + sz[u] - 1);
    }
};
