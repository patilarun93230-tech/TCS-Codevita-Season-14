#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M, B, K;
    cin >> N >> M >> B >> K;
    vector<string> g(N);
    for (auto &row : g) cin >> row;

    // dist[row][col][oxygen][switchMask]
    static int dist[20][20][6][32];
    memset(dist, 0x3f, sizeof(dist));

    // {time, row, col, oxygen, mask}
    priority_queue<array<int,5>, vector<array<int,5>>, greater<array<int,5>>> pq;

    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            if (g[i][j] == 'S') {
                dist[i][j][B][0] = 0;
                pq.push({0, i, j, B, 0});
            }

    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};

    while (!pq.empty()) {
        auto [t, r, c, o, mask] = pq.top();
        pq.pop();

        if (t > dist[r][c][o][mask]) continue;
        if (g[r][c] == 'X') {
            cout << t << endl;
            return 0;
        }

        for (int d = 0; d < 4; d++) {
            int x = r + dr[d], y = c + dc[d];
            if (x < 0 || y < 0 || x >= N || y >= M) continue;

            char ch = g[x][y];
            if (ch == '#') continue;

            // band gate
            if (ch >= 'A' && ch < 'A' + K && !(mask & (1 << (ch - 'A')))) continue;

            int cost = 1, no = o, nm = mask;

            if (ch == 'M') cost = 3;
            else if (ch == 'F') {
                if (o == 0) continue;
                cost = 2;
                no = o - 1;
            }
            else if (ch == 'O') no = B;
            else if (ch >= 'a' && ch < 'a' + K) nm |= 1 << (ch - 'a');

            if (t + cost < dist[x][y][no][nm]) {
                dist[x][y][no][nm] = t + cost;
                pq.push({t + cost, x, y, no, nm});
            }
        }
    }

    cout << -1 << endl;
}