#include <bits/stdc++.h>
using namespace std;

// Problem: Swap nodes at depths that are multiples of k, repeatedly for t queries.
// Input tree is given as 1-indexed nodes; -1 denotes null child.
// After each swap (applied to all nodes with depth % k == 0), output inorder traversal.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<int> L(n + 1), R(n + 1);
    for (int i = 1; i <= n; ++i) {
        int a, b; cin >> a >> b; L[i] = a; R[i] = b;
    }
    // Precompute depth of each node with BFS from root=1
    vector<int> depth(n + 1, 0);
    queue<int> q;
    depth[1] = 1;
    q.push(1);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        int l = L[u], r = R[u];
        if (l != -1) { depth[l] = depth[u] + 1; q.push(l); }
        if (r != -1) { depth[r] = depth[u] + 1; q.push(r); }
    }

    int t; cin >> t;
    vector<int> ks(t);
    for (int i = 0; i < t; ++i) cin >> ks[i];

    // For each k, swap all nodes with depth % k == 0, then output inorder
    auto do_swaps = [&](int k){
        for (int i = 1; i <= n; ++i) {
            if (depth[i] != 0 && depth[i] % k == 0) swap(L[i], R[i]);
        }
    };

    vector<int> out;
    out.reserve(n);
    function<void(int)> inorder = [&](int u){
        if (u == -1) return;
        inorder(L[u]);
        out.push_back(u);
        inorder(R[u]);
    };

    for (int i = 0; i < t; ++i) {
        int k = ks[i];
        do_swaps(k);
        out.clear();
        inorder(1);
        for (size_t j = 0; j < out.size(); ++j) {
            if (j) cout << ' ';
            cout << out[j];
        }
        cout << '\n';
    }

    return 0;
}
