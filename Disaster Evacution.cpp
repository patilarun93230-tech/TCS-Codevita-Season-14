#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const int INF = 1000000000;

struct Edge {
    int to;
    int cap;
    int flow;
    int rev;
};

class Dinic {
public:
    int n;
    vector<vector<Edge> > adj;
    vector<int> level;
    vector<int> ptr;

    Dinic(int nodes) {
        n = nodes;
        adj.assign(n, vector<Edge>());
        level.assign(n, -1);
        ptr.assign(n, 0);
    }

    void add_edge(int from, int to, int cap) {
        Edge a;
        a.to = to;
        a.cap = cap;
        a.flow = 0;
        a.rev = (int)adj[to].size();

        Edge b;
        b.to = from;
        b.cap = 0;
        b.flow = 0;
        b.rev = (int)adj[from].size();

        adj[from].push_back(a);
        adj[to].push_back(b);
    }

    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        level[s] = 0;
        queue<int> q;
        q.push(s);

        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (int i = 0; i < (int)adj[v].size(); ++i) {
                Edge &edge = adj[v][i];
                if (edge.cap - edge.flow > 0 && level[edge.to] == -1) {
                    level[edge.to] = level[v] + 1;
                    q.push(edge.to);
                }
            }
        }
        return level[t] != -1;
    }

    int dfs(int v, int t, int pushed) {
        if (pushed == 0) return 0;
        if (v == t) return pushed;

        for (int &cid = ptr[v]; cid < (int)adj[v].size(); ++cid) {
            Edge &edge = adj[v][cid];
            int tr = edge.to;
            if (level[v] + 1 != level[tr] || edge.cap - edge.flow == 0) continue;

            int avail = edge.cap - edge.flow;
            int tr_pushed = dfs(tr, t, pushed < avail ? pushed : avail);
            if (tr_pushed == 0) continue;

            edge.flow += tr_pushed;
            adj[tr][edge.rev].flow -= tr_pushed;
            return tr_pushed;
        }
        return 0;
    }

    int max_flow(int s, int t) {
        int flow = 0;
        while (bfs(s, t)) {
            fill(ptr.begin(), ptr.end(), 0);
            while (true) {
                int pushed = dfs(s, t, INF);
                if (pushed == 0) break;
                flow += pushed;
            }
        }
        return flow;
    }
};

struct Road {
    int u, v, c, t, k;
};

struct Center {
    int z, cap;
};

int get_node(int zone, int time, int H) {
    return 1 + (zone - 1) * (H + 1) + time;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, M, S, D;
    if (!(cin >> N >> M >> S >> D)) return 0;

    vector<int> residents(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        cin >> residents[i];
    }

    vector<Road> roads(M);
    for (int i = 0; i < M; ++i) {
        cin >> roads[i].u >> roads[i].v >> roads[i].c >> roads[i].t >> roads[i].k;
    }

    vector<Center> centers(D);
    for (int i = 0; i < D; ++i) {
        cin >> centers[i].z >> centers[i].cap;
    }

    int H;
    cin >> H;

    int num_zone_nodes = N * (H + 1);
    int SRC = 0;
    int SNK = 1 + num_zone_nodes + D;
    Dinic dinic(SNK + 1);

    
    for (int i = 1; i <= N; ++i) {
        if (residents[i] > 0) {
            dinic.add_edge(SRC, get_node(i, 0, H), residents[i]);
        }
    }

    
    for (int i = 1; i <= N; ++i) {
        for (int t = 0; t < H; ++t) {
            dinic.add_edge(get_node(i, t, H), get_node(i, t + 1, H), INF);
        }
    }

    
    for (int i = 0; i < M; ++i) {
        Road r = roads[i];
        int max_start_time = r.k - 1;
        if (H - r.t < max_start_time) {
            max_start_time = H - r.t;
        }
        for (int t = 0; t <= max_start_time; ++t) {
            if (t + r.t >= 0 && t + r.t <= H) {
                dinic.add_edge(get_node(r.u, t, H), get_node(r.v, t + r.t, H), r.c);
            }
        }
    }

    
    for (int j = 0; j < D; ++j) {
        int center_node = 1 + num_zone_nodes + j;
        int z = centers[j].z;
        int cap = centers[j].cap;

        for (int t = 0; t <= H; ++t) {
            dinic.add_edge(get_node(z, t, H), center_node, INF);
        }
        dinic.add_edge(center_node, SNK, cap);
    }

    cout << dinic.max_flow(SRC, SNK) << "\n";

    return 0;
}