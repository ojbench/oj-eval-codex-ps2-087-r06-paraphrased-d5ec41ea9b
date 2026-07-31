#include <bits/stdc++.h>
using namespace std;

static void fill_states(long long balls, int depth, int node, vector<int>& states) {
    states[node] = (balls & 1LL) ? 1 : 0;
    if (depth == 1) return;
    long long left = (balls + 1) / 2;
    long long right = balls / 2;
    fill_states(left, depth - 1, node * 2, states);
    fill_states(right, depth - 1, node * 2 + 1, states);
}

static int last_position(long long balls, int depth, int node) {
    if (depth == 1) return node;
    long long left = (balls + 1) / 2;
    long long right = balls / 2;
    if (balls & 1LL) return last_position(left, depth - 1, node * 2);
    return last_position(right, depth - 1, node * 2 + 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int D;
    long long n;
    if (!(cin >> D >> n)) return 0;

    int total_nodes = (1 << D) - 1;
    vector<int> states(total_nodes + 1, 0);
    fill_states(n, D, 1, states);

    cout << last_position(n, D, 1) << '\n';
    int first_leaf = 1 << (D - 1);
    for (int i = first_leaf; i <= total_nodes; ++i) {
        if (i > first_leaf) cout << ' ';
        cout << states[i];
    }
    cout << '\n';
    return 0;
}
