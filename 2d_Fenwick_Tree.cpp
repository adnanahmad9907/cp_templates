
struct Fenwick2D
{
    int n, m;
    vector<vector<ll>> bit, a;

    Fenwick2D(vector<vector<ll>> &arr)
    {
        n = arr.size();
        m = arr[0].size();

        bit.assign(n + 1, vector<ll>(m + 1, 0));
        a.assign(n, vector<ll>(m, 0));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
            {
                update(i, j, arr[i][j]);
            }
    }

    // assign
    void update(int x, int y, ll val)
    {
        ll diff = val - a[x][y];
        a[x][y] = val;

        x++, y++;

        for (int i = x; i <= n; i += (i & -i))
            for (int j = y; j <= m; j += (j & -j))
                bit[i][j] += diff;
    }

    // sum of [0..x][0..y]
    ll query(int x, int y)
    {
        x++, y++;
        ll ans = 0;

        for (int i = x; i > 0; i -= (i & -i))
            for (int j = y; j > 0; j -= (j & -j))
                ans += bit[i][j];

        return ans;
    }

    // Rectangle sum [x1..x2][y1..y2]
    ll query(int x1, int y1, int x2, int y2)
    {
        return query(x2, y2) - query(x1 - 1, y2) - query(x2, y1 - 1) + query(x1 - 1, y1 - 1);
    }
};
