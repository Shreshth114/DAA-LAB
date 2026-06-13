#include <stdio.h>
#include <stdlib.h>

int dist[5];
int visited[5];

int Extractmin(int dist[], int n){
    int u;
    int min = 999;

    for(int i = 0; i < n; i++){
        if(visited[i] == 0 && dist[i] < min){
            u = i;
            min = dist[i];
        }
    }
    return u;
}

void dijkstra(int w[5][5], int n, int source){

    for(int i = 0; i < n; i++){
        dist[i] = 999;
        visited[i] = 0;
    }
    dist[source] = 0;
    int ne = 0;

    while(ne != n - 1){
        int u = Extractmin(dist, n);
        visited[u] = 1;
        ne++;

        for(int v = 0; v < n; v++){
            if(visited[v] == 0 && dist[u] + w[u][v] < dist[v]){
                dist[v] = dist[u] + w[u][v];
            }
        }
    }
}

int main(){
    int w[5][5] = {
        {0,10,20,999,999},      //999 means infinity here
        {10,0,20,30,999},
        {20,20,0,30,40},
        {999,30,30,0,50},
        {999,999,40,50,0}
    };

    int source = 0;
    dijkstra(w, 5, source);

    for(int v = 0; v < 5; v++){
        printf("\nshortet distance %d---->%d=%d\n", source, v, dist[v]);
    }

    return 0;
}
