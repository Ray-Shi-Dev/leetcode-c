#define INF 100000000

int findTheCity(int n, int** edges, int edgesSize, int* edgesColSize, int distanceThreshold) {
    int dist[100][100];
    int i, j, k, e;
    int ans = -1;
    int minCount = n + 1;
    for(i = 0; i < n; i++){
        for(j = 0; j < n; j++){
            if(i == j){
                dist[i][j] = 0;
            }
            else{
                dist[i][j] = INF;
            }
        }
    }
    for(e = 0; e < edgesSize; e++){
        int u = edges[e][0];
        int v = edges[e][1];
        int w = edges[e][2];
        dist[u][v] = w;
        dist[v][u] = w;
    }
    for(k = 0; k < n; k++){
        for(j = 0; j < n; j++){
            for(i = 0; i < n; i++){
                if(dist[i][k] + dist[k][j] < dist[i][j]){
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }
    for(i = 0; i < n; i++){
        int count = 0;
        for(j = 0; j < n; j++){
            if(i != j && dist[i][j] <= distanceThreshold){
                count = count + 1;
            }
        }
        if(count <= minCount){
            minCount = count;
            ans = i;
        }
    }
    return ans;
}
