#include <stdio.h>
#define MAX 100

int parent[MAX];
int rank[MAX];

void make_set(int v){
    parent[v] = v;
    rank[v] = 0;
}

int find_set(int v){
    if(v == parent[v])
        return v;

    return parent[v] = find_set(parent[v]);
}

void union_sets(int a, int b){
    a = find_set(a);
    b = find_set(b);

    if(a != b){
        if(rank[a] < rank[b]){
            parent[a] = b;
        }
        else if(rank[a] > rank[b]){
            parent[b] = a;
        }
        else{
            parent[b] = a;
            rank[a]++;
        }
    }
}

void samegroup(int a, int b){
    if(find_set(a) == find_set(b))
        printf("%d and %d are in the same group\n", a, b);
    else
        printf("%d and %d are not in the same group\n", a, b);
}

int main(){
    int n = 8;
    for(int i = 1; i <= n; i++){
        make_set(i);
    }

    union_sets(1, 2);
    union_sets(3, 4);
    union_sets(5, 6);
    union_sets(7, 8);

    union_sets(1, 3);
    union_sets(5, 7);

    samegroup(2, 8);
    samegroup(4, 1);
    samegroup(5, 8);
    samegroup(6, 3);

    return 0;
}
