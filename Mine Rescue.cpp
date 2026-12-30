#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

struct Tunnel {
    int to;
    int time;
    int ox;
    int collapse_id; 
};

struct State {
    int dist;
    int u;
    int ox;
    int w_mask;
    int c_mask;

    bool operator>(const State& other) const {
        return dist > other.dist;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, M, B, K;
    if (!(cin >> N >> M >> B >> K)) return 0;

    vector<pair<int, int>> raw_edges(M);
    vector<int> edge_time(M), edge_ox(M);
    for (int i = 0; i < M; ++i) {
        int u, v, t, o;
        cin >> u >> v >> t >> o;
        raw_edges[i] = {u, v};
        edge_time[i] = t;
        edge_ox[i] = o;
    }

    
    vector<int> worker_id_of_chamber(N + 1, -1);
    for (int i = 0; i < K; ++i) {
        int ch;
        cin >> ch;
        worker_id_of_chamber[ch] = i;
    }

    
    int R;
    cin >> R;
    vector<bool> is_refill(N + 1, false);
    string line;
    getline(cin, line); // newline consume करें
    if (R > 0) {
        string refill_line;
        while (getline(cin, refill_line)) {
            bool has_num = false;
            for (char ch : refill_line) {
                if (!isspace((unsigned char)ch)) {
                    has_num = true;
                    break;
                }
            }
            if (has_num) {
                stringstream ss(refill_line);
                int ch, cnt = 0;
                while (cnt < R && (ss >> ch)) {
                    if (ch >= 1 && ch <= N) is_refill[ch] = true;
                    cnt++;
                }
                break;
            }
        }
    }

    
    int C;
    cin >> C;
    vector<pair<int, int>> collapse_pairs(C);
    for (int i = 0; i < C; ++i) {
        int u, v;
        cin >> u >> v;
        collapse_pairs[i] = {u, v};
    }

    int S, D;
    cin >> S >> D;

    
    vector<vector<Tunnel>> adj(N + 1);
    for (int i = 0; i < M; ++i) {
        int u = raw_edges[i].first;
        int v = raw_edges[i].second;
        int col_id = -1;
        for (int c = 0; c < C; ++c) {
            int cu = collapse_pairs[c].first;
            int cv = collapse_pairs[c].second;
            if ((u == cu && v == cv) || (u == cv && v == cu)) {
                col_id = c;
                break;
            }
        }
        adj[u].push_back({v, edge_time[i], edge_ox[i], col_id});
        adj[v].push_back({u, edge_time[i], edge_ox[i], col_id});
    }

    int full_w_mask = (1 << K) - 1;
    int max_c_mask = 1 << C;
    const int INF = 1e9;

    
    vector<vector<vector<vector<int>>>> dist(
        N + 1,
        vector<vector<vector<int>>>(
            B + 1,
            vector<vector<int>>(1 << K, vector<int>(max_c_mask, INF))
        )
    );

    int start_w_mask = 0;
    if (worker_id_of_chamber[S] != -1) {
        start_w_mask |= (1 << worker_id_of_chamber[S]);
    }
    int start_ox = B; 

    priority_queue<State, vector<State>, greater<State>> pq;
    dist[S][start_ox][start_w_mask][0] = 0;
    pq.push({0, S, start_ox, start_w_mask, 0});

    while (!pq.empty()) {
        State cur = pq.top();
        pq.pop();

        int d = cur.dist;
        int u = cur.u;
        int ox = cur.ox;
        int w_mask = cur.w_mask;
        int c_mask = cur.c_mask;

        if (d > dist[u][ox][w_mask][c_mask]) continue;

        if (u == D && w_mask == full_w_mask) {
            cout << d << "\n";
            return 0;
        }

        for (size_t i = 0; i < adj[u].size(); ++i) {
            const Tunnel& t = adj[u][i];
            if (ox < t.ox) continue;

            int next_c_mask = c_mask;
            if (t.collapse_id != -1) {
                if (c_mask & (1 << t.collapse_id)) continue; // पहले ही collapse हो चुकी है
                next_c_mask |= (1 << t.collapse_id);
            }

            int next_ox = ox - t.ox;
            if (is_refill[t.to]) {
                next_ox = B;
            }

            int next_w_mask = w_mask;
            if (worker_id_of_chamber[t.to] != -1) {
                next_w_mask |= (1 << worker_id_of_chamber[t.to]);
            }

            int next_dist = d + t.time;
            if (next_dist < dist[t.to][next_ox][next_w_mask][next_c_mask]) {
                dist[t.to][next_ox][next_w_mask][next_c_mask] = next_dist;
                pq.push({next_dist, t.to, next_ox, next_w_mask, next_c_mask});
            }
        }
    }

    cout << -1 << "\n";
    return 0;
}