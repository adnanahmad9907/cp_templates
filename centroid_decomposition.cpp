
vector<vector<ll>> adj;
ll n, k, ans = 0;
vector<ll> dp, vis, cnt;

void dfs(ll i, ll par)
{
    dp[i] = 1;
    for (auto j : adj[i])
    {
        if (j == par || vis[j])
            continue;
        dfs(j, i);
        dp[i] += dp[j];
    }
}
ll get_centroid(ll i, ll par, ll size)
{
    for (auto j : adj[i])
    {
        if (j == par || vis[j])
        {
            continue;
        }

        if (dp[j] * 2 > size)
        {
            return get_centroid(j, i, size);
        }
    }
    return i;
}

// void collect(ll i, ll par, ll d, vector<ll> &v)
// {
//     if (d > k)
//         return;

//     v.push_back(d);

//     for (auto j : adj[i])
//     {
//         if (j == par || vis[j])
//             continue;
//         collect(j, i, d + 1, v);
//     }
// }

void decompose(ll i)
{
    // find the updated tree sizes
    dfs(i, -1);

    ll centroid = get_centroid(i, -1, dp[i]);

    vis[centroid] = 1;
    // do whatever you want to do in o (subtree size) example counting paths with k length
    // cnt[0] = 1;
    // vector<ll> used = {0};

    // for (auto u : adj[centroid])
    // {
    //     if (vis[u])
    //         continue;

    //     vector<ll> v;
    //     // collect the current child
    //     collect(u, centroid, 1, v);
    //     // count
    //     for (auto d : v)
    //     {
    //         ans += cnt[k - d];
    //     }
    //     // insert them in the cnt
    //     for (auto d : v)
    //     {
    //         cnt[d]++;
    //         used.push_back(d);
    //     }
    // }

    // // clear the cnt
    // for (auto d : used)
    //     cnt[d] = 0;

    // Decompose
    for (auto u : adj[centroid])
    {
        if (!vis[u])
            decompose(u);
    }
}
