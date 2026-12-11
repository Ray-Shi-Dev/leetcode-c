#define INF 100000000

int findCheapestPrice(int n, int** flights, int flightsSize, int* flightsColSize, int src, int dst, int k) {
    int dist[100];
    int temp[100];
    int i, e, round;
    for(i = 0; i < n; i++){
        dist[i] = INF;
    }
    dist[src] = 0;
    for(round = 0; round < k + 1; round++){
        for(i = 0; i < n; i++){
            temp[i] = dist[i];
        }
        for(e = 0; e < flightsSize; e++){
            int u = flights[e][0];
            int v = flights[e][1];
            int w = flights[e][2];
            if(dist[u] != INF && dist[u] + w < temp[v]){
                temp[v] = dist[u] + w;
            }
        }
        for(i = 0; i < n; i++){
            dist[i] = temp[i];
        }
    }
    if(dist[dst] == INF){
        return -1;
    }
    return dist[dst];
}
