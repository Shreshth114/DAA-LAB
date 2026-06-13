#include <stdio.h>
#include <limits.h>

int c[10][10], s[10][10];

int matrixChainOrder(int d[], int n){
    for(int i = 1; i <= n; i++){
        c[i][i] = 0;
    }

    for(int L = 2; L <= n; L++){
        for(int i = 1; i <= n - L + 1; i++){
            int j = i + L - 1;
            c[i][j] = INT_MAX;

            for(int k = i; k <= j - 1; k++){
                int cost = c[i][k] + 
                           c[k + 1][j] + 
                           d[i - 1] * d[k] * d[j];

                if(cost < c[i][j]){
                    c[i][j] = cost;
                    s[i][j] = k;
                }
            }
        }
    }

    return c[1][n];
}

void printOptimal(int i, int j){
    if(i == j){
        printf("A%d", i);
        return;
    }

    printf("(");
    printOptimal(i, s[i][j]);
    printOptimal(s[i][j] + 1, j);
    printf(")");
}

int main(){
    int d[] = {2, 3, 4, 5, 6};
    int n = 4;

    int result = matrixChainOrder(d, n);

    printf("Minimum number of Scalar multiplications = %d\n", result);
    printOptimal(1, n);

    return 0;
}
