
struct Fenwick
{
    int n;
    vector<ll> bit, a;
    //
    Fenwick(vector<ll> &v)
    {
        n = v.size();
        bit.assign(n + 1, 0);
        a = v;
        for (int i = 0; i < n; i++)
            update(i, a[i]);
    }

    // Assign a[i] = x
    void update(int i, ll x)
    {
        ll diff = x - a[i];
        a[i] = x;

        i++; // Convert to 1-based

        while (i <= n)
        {
            bit[i] += diff;
            i += (i & -i);
        }
    }

    // Prefix sum [0, i]
    ll query(int i)
    {
        i++; // Convert to 1-based
        ll ans = 0;

        while (i > 0)
        {
            ans += bit[i];
            i -= (i & -i);
        }
        return ans;
    }

    // Range sum [l,r]
    ll query(int l, int r)
    {
        return query(r) - query(l - 1);
    }
};
