#include <iostream>
#include "graph.h"
#include <queue>

using namespace std;

/*
function shortest_path_with_K_free_edges(graph, start, goal, K):
    let N = number of nodes
    # dp[u][k] = min cost to reach u using k free edges
    create dp[N][K+1] filled with +∞
    dp[start][0] = 0

    # priority queue holds (cost, node u, k)
    pq = min_priority_queue()
    pq.push( (0, start, 0) )

    while pq not empty:

        (cost, u, k) = pq.pop_min()

        # Skip outdated entries
        if cost != dp[u][k]:
            continue
        for each edge (u → v) with weight w:
            # 1. Use the edge normally
            new_cost = cost + w
            if new_cost < dp[v][k]:
                dp[v][k] = new_cost
                pq.push( (new_cost, v, k) )
            # 2. Use a free-edge discount
            if k < K:
                if cost < dp[v][k+1]:
                    dp[v][k+1] = cost
                    pq.push( (cost, v, k+1) )

    # the answer is the best dp[goal][0..K]
    answer = min(dp[goal][0..K])
    return answer

*/



void print_list(int ** dp, int N, int K) {
    cout << "---------------" << endl;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < K+1; j++) {
            cout << dp[i][j] << " ";
        }
        cout << endl;
    }
}

struct Path {
    int cost;
    int node;
    int k;
    Path(int c, int n, int k) : cost(c), node(n), k(k) {}
};

bool operator<(Path pa, Path pb) {
    return pa.cost < pb.cost;
}


int K_Dijkstra(Graph graph, int N, int K) {
    // dp[u][k] = min cost to reach u using k free edges
    int ** dp = new int*[N];
    for (int i = 0; i < N; i++) {
        dp[i] = new int[K+1];
        for (int j = 0; j < K+1; j++)
            dp[i][j] = __INT32_MAX__;
    }
    dp[0][0] = 0;

    // priority queue holds (cost, node u, k)
    std::priority_queue<Path> pq;
    // 0 cost, 0 start, 0 k
    pq.push( Path(0, 0, 0) );

    while (!pq.empty()) {
        Path p = pq.top();
        int cost = p.cost; int k = p.k; int u = p.node;
        pq.pop();

        if (cost != dp[u][k])
            continue;

        for (int v = 0; v < N; v++) {
            int w = graph.matrix[u][v];
            if (!w) continue;
            int new_cost = cost + w;
            if (new_cost < dp[v][k]) { 
                dp[v][k] = new_cost;
                pq.push( Path(new_cost, v, k) );
            }

            if (k < K) {
                if (cost < dp[v][k + 1]) { 
                    dp[v][k + 1] = cost;
                    pq.push( Path(cost, v, k+1) );
                }
            }
        }
    }
    int min = dp[N-1][0];
    for (int i = 0; i < K+1; i++) {
        int new_min = dp[N-1][i];
        if (new_min < min)
            min = new_min;
    }
    return min;
}
/*

*/


int main() {

    int N, M, K;
    cin >> N >> M >> K;
    Graph g(N);
    for (int i = 0; i < M; i++) {
        int s, d, cost;
        cin >> s >> d >> cost;
        g.matrix[s - 1][d - 1] = cost;
        g.matrix[d - 1][s - 1] = cost;
    }
    int result = K_Dijkstra(g, N, K);
    cout << result << endl;

    return 0;
}

