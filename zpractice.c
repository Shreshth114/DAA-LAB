#include<stdio.h>
#include<stdlib.h>
#define n 6

int queue[n],front,rear;
int min(int a,int b){
    if(a<b) return a;
    else return b;
}

void enqueue(int x){
    queue[rear++] = x;
}

int dequeue(){
    return queue[front++];
}

int BFS(int graph[n][n],int s,int t , int parent[]){
    int visited[n];

    for(int i=0;i<n;i++){
        visited[i]=0;
    }
    front=rear=0;
    enqueue(s);
    visited[s]=1;
    parent[s]=-1;

    while(front<rear){
        int u=dequeue();

        for(int v=0;v<n;v++){
            if(visited[v]==0 && graph[u][v]>0){
            enqueue(v);
            visited[v]=1;
            parent[v]=u;
            }
        }
    }

    return visited[t];
}

int EdmondsKarp(int graph[n][n],int s,int t){
    int Graph[n][n];
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            Graph[i][j]=graph[i][j];
        }
    }

    int parent[n];
    int ans=0;
    while(BFS(Graph,s,t,parent)){
        int flow_path=999;
        for(int v=t;v!=s;v=parent[v]){
            int u=parent[v];
            flow_path=min(flow_path,Graph[u][v]);
        }
        
        for(int v=t;v!=s;v=parent[v]){
            int u=parent[v];
            Graph[u][v]-=flow_path;
            Graph[v][u]+=flow_path;

        }
        ans+=flow_path;
    }
    return ans;
}


int main(){
    int g[n][n]={
        {0,16,13,0,0,0},
        {0,0,0,12,0,0},
        {0,0,0,0,14,0},
        {0,0,0,0,0,20},
        {0,0,0,7,0,4},
        {0,0,0,0,0,0}
    };


}
