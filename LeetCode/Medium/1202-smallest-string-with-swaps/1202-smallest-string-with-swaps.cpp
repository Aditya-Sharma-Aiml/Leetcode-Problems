
class Solution {
public:
    vector<int> p, sz;

    int find(int x) {
        if (p[x] == x) return x;
        return p[x] = find(p[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b]) swap(a, b);

        p[b] = a;
        sz[a] += sz[b];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        p.resize(n);
        sz.assign(n, 1);
        iota(p.begin(), p.end(), 0);

        for (auto &v : pairs)
            unite(v[0], v[1]);

        unordered_map<int, vector<int>> mp;

        for (int i = 0; i < n; i++)
            mp[find(i)].push_back(i);

        for (auto &it : mp) {
            vector<int> idx = it.second;
            string t = "";

            for (int i : idx)
                t += s[i];

            sort(idx.begin(), idx.end());
            sort(t.begin(), t.end());

            for (int i = 0; i < idx.size(); i++)
                s[idx[i]] = t[i];
        }

        return s;
    }
};
