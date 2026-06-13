#include <stdio.h>

#define n 6

int queue[n], front, rear;

int min(int a, int b){
    if(a<b) return a;
    else return b;
}

void enqueue(int x){
    queue[rear++] = x;
}

int dequeue(){
    return queue[front++];
}

//let say the path we took is 1->3->8  so parent of 1 is 3, parent of 3 is 8 like that
int bfs(int Graph[n][n], int s, int t, int parent[]){           //s is the source and t is the sink, parent aray stores the path we took
    int visited[n];

    for(int i = 0; i < n; i++){
        visited[i] = 0;
    }

    front = rear = 0;

    enqueue(s);
    visited[s] = 1;
    parent[s] = -1;         //the source has no parent

    while(front < rear){                //jb tk queue empty nhi ho jata
        int u = dequeue();

        for(int v = 0; v < n; v++){
            if(visited[v] == 0 && Graph[u][v] > 0){         //if not visited and path exists
                enqueue(v);
                visited[v] = 1;
                parent[v] = u;                  //store it in the path array    
            }
        }
    }

    return visited[t];
}

int EdmondsKarp(int graph[n][n], int s, int t){             //s is the source and t is the sink
    int Graph[n][n];

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            Graph[i][j] = graph[i][j];
        }
    }

    int parent[n];                                          //to store the path
    int ans = 0;                                       //final ans which we want that is the summation of all flows

    while(bfs(Graph, s, t, parent)){        //While Source can still reach Sink
        int path_flow = 9999;

        for(int v = t; v != s; v = parent[v]){              //ulta chl rhe like if path is 1->2->3 we are traversing 3->2->1
            int u = parent[v];
            path_flow = min(path_flow, Graph[u][v]);
        }

        for(int v = t; v != s; v = parent[v]){
            int u = parent[v];

            Graph[u][v] -= path_flow;
            Graph[v][u] += path_flow;
        }

        ans += path_flow;              //sumation of total flow
    }

    return ans;
}

int main(){
    int graph[n][n] = {
        {0,16,13,0,0,0},
        {0,0,0,12,0,0},
        {0,4,0,0,14,0},
        {0,0,9,0,0,20},
        {0,0,0,7,0,4},
        {0,0,0,0,0,0}
    };

    int source = 0;
    int sink = 5;

    printf("Maximum Flow = %d\n", EdmondsKarp(graph, source, sink));

    return 0;
}
