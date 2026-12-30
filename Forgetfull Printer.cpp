#include <bits/stdc++.h>
using namespace std;

// Rope: text ke tukde, O(1) mein jodne ke liye. id 0 = empty
struct Rope { int l, r; char c; };
vector<Rope> R(1);

int leaf(char c) { R.push_back({0, 0, c}); return R.size() - 1; }
int cat(int a, int b) {
    if (!a) return b;
    if (!b) return a;
    R.push_back({a, b, 0});
    return R.size() - 1;
}

// last character alag karo (rotation se text same rehta hai)
pair<int,char> popLast(int t) {
    if (R[t].c) return {0, R[t].c};
    while (!R[R[t].r].c) {
        int x = R[t].r;
        int a = R[x].l, b = R[x].r;
        int left = cat(R[t].l, a);
        R[t].l = left;
        R[t].r = b;
    }
    return {R[t].l, R[R[t].r].c};
}

// Persistent stack of unprotected characters
struct Node {
    int par, jump, depth;
    char c;
    int gap;   // is char se pehle wale protected chars
    int span;  // yahan se jump tak ke saare gaps
    int full;  // segment ke start se is char tak ka text
};
vector<Node> S(1, Node{0, 0, 0, 0, 0, 0, 0});

struct State { int prefix, top, tail; };

void pushChar(State &s, char c, int gap) {
    int p = s.top;
    Node n;
    n.par = p;
    n.depth = S[p].depth + 1;
    n.c = c;
    n.gap = gap;
    int j = S[p].jump, jj = S[j].jump;
    if (S[p].depth - S[j].depth == S[j].depth - S[jj].depth && p != 0 && j != 0) {
        n.jump = jj;
        n.span = cat(cat(S[j].span, S[p].span), gap);
    } else {
        n.jump = p;
        n.span = gap;
    }
    int leafId = leaf(c);
    n.full = cat(cat(S[p].full, gap), leafId);
    S.push_back(n);
    s.top = S.size() - 1;
    s.tail = 0;
}

// k tak unprotected chars delete karo, protected bache rehte hain
bool eraseK(State &s, int k) {
    if (!s.top) return false;
    int target = max(0, S[s.top].depth - k);
    int x = s.top, acc = s.tail;
    while (S[x].depth > target) {
        if (S[S[x].jump].depth >= target) {
            acc = cat(S[x].span, acc);
            x = S[x].jump;
        } else {
            acc = cat(S[x].gap, acc);
            x = S[x].par;
        }
    }
    s.top = x;
    s.tail = acc;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    R.reserve(4000000);
    S.reserve(100005);

    int n;
    cin >> n;
    State cur{0, 0, 0};
    vector<State> history;

    while (n--) {
        string cmd;
        cin >> cmd;
        State old = cur;
        bool ok = false;

        if (cmd == "PRINT") {
            char c;
            cin >> c;
            if (c == '#') {
                int seg = cat(S[cur.top].full, cur.tail);
                cur = {cat(cur.prefix, seg), 0, 0};
                ok = true;
            } else if (c == '~') {
                ok = eraseK(cur, 1);
            } else {
                if (isupper((unsigned char)c)) eraseK(cur, 1);
                pushChar(cur, c, cur.tail);
                ok = true;
            }
        } else if (cmd == "BACKSPACE") {
            ok = eraseK(cur, 1);
        } else if (cmd == "ERASE") {
            int k;
            cin >> k;
            ok = eraseK(cur, k);
        } else if (cmd == "LOCK") {
            if (cur.tail) {              // last char protected hai -> unlock
                auto [rest, c] = popLast(cur.tail);
                pushChar(cur, c, rest);
                ok = true;
            } else if (cur.top) {        // last char unprotected hai -> lock
                Node t = S[cur.top];
                int leafId = leaf(t.c);
                cur.tail = cat(t.gap, leafId);
                cur.top = t.par;
                ok = true;
            }
        } else if (cmd == "UNDO") {
            if (!history.empty()) {
                cur = history.back();
                history.pop_back();
            }
        }

        if (ok) history.push_back(old);
    }

    // final text nikalo (bina recursion)
    int root = cat(cur.prefix, cat(S[cur.top].full, cur.tail));
    string out;
    vector<int> st;
    if (root) st.push_back(root);
    while (!st.empty()) {
        int x = st.back();
        st.pop_back();
        if (R[x].c) out += R[x].c;
        else {
            st.push_back(R[x].r);
            st.push_back(R[x].l);
        }
    }
    cout << out << '\n';
}