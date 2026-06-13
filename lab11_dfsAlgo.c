#include<stdio.h>
#define n 5

int time = 0;
int visited[10], d[10], f[10];

void DFS_Traverse(int g[n][n], int u){
    visited[u] = 1;

    time++;
    d[u] = time;

    for(int i = 0; i < n; i++){
        if(g[u][i] == 1 && visited[i] == 0){
            DFS_Traverse(g, i);
        }
    }

    time++;
    f[u] = time;

    printf("%d-->", u);
}

void DFS(int g[n][n]){
    for(int i = 0; i < n; i++)
        visited[i] = 0;

    for(int i= 0; i < n; i++){
        if(visited[i] == 0)
            DFS_Traverse(g, i);
    }
}

int main(){
    int g[n][n] = {
        {0,1,1,0,0},
        {0,0,0,1,1},
        {0,0,0,0,0},
        {0,0,0,0,0},
        {0,0,0,0,0}
    };

    printf("DFS Traversal order:\n");

    DFS(g);
    printf("\nVertex\tDiscovery\tFinish\n");
    
    for(int i = 0; i < n; i++){
        printf("%d\t%d\t\t%d\n", i, d[i], f[i]);
    }

    return 0;
}
