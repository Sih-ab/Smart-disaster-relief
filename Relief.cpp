#include <iostream>
#include <climits>
using namespace std;

const int N = 5;
const int INF = INT_MAX;

string zone[N] = {"Dhaka", "Barisal", "Khulna", "Barguna", "Bhola"};

int graph[N][N] = {
    {  0, 180, 178,   0,   0},
    {180,   0,   0,  95,  70},
    {178,   0,   0,   0,   0},
    {  0,  95,   0,   0,  55},
    {  0,  70,   0,  55,   0}
};

// ── DIJKSTRA ─────────────────────────────────────
void dijkstra() {
    int dist[N], visited[N], parent[N];
    for (int i = 0; i < N; i++)
        dist[i] = INF, visited[i] = 0, parent[i] = -1;

    dist[0] = 0;
    for (int i = 0; i < N; i++) {
        int u = -1;
        for (int j = 0; j < N; j++)
            if (!visited[j] && (u == -1 || dist[j] < dist[u]))
                u = j;

        visited[u] = 1;
        for (int v = 0; v < N; v++)
            if (graph[u][v] && dist[u] + graph[u][v] < dist[v])
                dist[v] = dist[u] + graph[u][v], parent[v] = u;
    }

    cout << "\n=== DIJKSTRA: Shortest Routes ===\n";
    for (int i = 1; i < N; i++) {
        cout << zone[0] << " -> " << zone[i]
             << " = " << dist[i] << " km\n";
    }
}

// ── KRUSKAL MST ──────────────────────────────────
int par[N];
int find(int x) { return par[x] == x ? x : par[x] = find(par[x]); }

void kruskal() {
    int eu[] = {0,0,1,1,3};
    int ev[] = {1,2,3,4,4};
    int ew[] = {180,178,95,70,55};
    int edges = 5;

    for (int i = 0; i < N; i++) par[i] = i;

    cout << "\n=== KRUSKAL MST: Min Cost Network ===\n";
    int total = 0;

    for (int i = 0; i < edges - 1; i++)
        for (int j = i + 1; j < edges; j++)
            if (ew[i] > ew[j]) {
                swap(eu[i], eu[j]);
                swap(ev[i], ev[j]);
                swap(ew[i], ew[j]);
            }

    for (int i = 0; i < edges; i++) {
        int pu = find(eu[i]), pv = find(ev[i]);
        if (pu != pv) {
            par[pu] = pv;
            cout << zone[eu[i]] << " -- "
                 << zone[ev[i]] << " : " << ew[i] << " km\n";
            total += ew[i];
        }
    }
    cout << "Total Cost: " << total << " km\n";
}

// ── BFS ──────────────────────────────────────────
void bfs() {
    int dist[N], queue[N], front = 0, back = 0;
    for (int i = 0; i < N; i++) dist[i] = -1;

    dist[0] = 0;
    queue[back++] = 0;

    while (front < back) {
        int u = queue[front++];
        for (int v = 0; v < N; v++)
            if (graph[u][v] && dist[v] == -1)
                dist[v] = dist[u] + 1, queue[back++] = v;
    }

    cout << "\n=== BFS: Zone Reachability ===\n";
    for (int i = 1; i < N; i++)
        cout << zone[i] << " : "
             << (dist[i] == -1 ? "UNREACHABLE"
                               : to_string(dist[i]) + " hop(s) [REACHABLE]")
             << "\n";
}

// ── GREEDY ───────────────────────────────────────
void greedy() {
    string name[]  = {"Barguna", "Bhola", "Barisal", "Khulna"};
    int priority[] = {      90,      75,        50,       40 };
    int demand[]   = {     300,     200,       150,      100 };
    int supply = 500;

    cout << "\n=== GREEDY: Supply Allocation ===\n";
    cout << "Available Supply: " << supply << " units\n\n";

    for (int i = 0; i < 3; i++)
        for (int j = i + 1; j < 4; j++)
            if (priority[i] < priority[j]) {
                swap(priority[i], priority[j]);
                swap(demand[i],   demand[j]);
                swap(name[i],     name[j]);
            }

    for (int i = 0; i < 4; i++) {
        int give = min(demand[i], supply);
        supply -= give;
        cout << name[i] << " | demand=" << demand[i]
             << " given=" << give
             << (give == demand[i] ? " [DONE]\n" : " [PARTIAL]\n");
    }
}

int main() {
    cout << " DISASTER RELIEF SYSTEM\n";
    cout << "==========================\n";

    dijkstra();
    kruskal();
    bfs();
    greedy();

    cout << "\n================================\n";
    cout << " All 4 algorithms done!\n";
    cout << "================================\n";
    return 0;
}
