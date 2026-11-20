
// Two Stack Aggregate crazy Queue
// author: adnanahmad

function<ll(ll, ll)> F = [](ll a, ll b)
{
    return a + b;
};

ll Ne = 0LL;

struct Queue
{
    stack<pair<ll, ll>> in, out;

    void push(ll x)
    {
        ll val = x;
        if (!in.empty())
            val = F(in.top().second, x);

        in.push({x, val});
    }

    void pop()
    {
        if (out.empty())
        {
            while (!in.empty())
            {
                ll x = in.top().first;
                in.pop();

                ll val = x;
                if (!out.empty())
                    val = F(x, out.top().second);

                out.push({x, val});
            }
        }

        out.pop();
    }

    ll query()
    {
        ll a = in.empty() ? Ne : in.top().second;
        ll b = out.empty() ? Ne : out.top().second;

        return F(b, a);
    }

    bool empty()
    {
        return in.empty() && out.empty();
    }

    ll size()
    {
        return in.size() + out.size();
    }
};
