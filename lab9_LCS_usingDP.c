#include <stdio.h>
#include <string.h>

int c[100][100];

int max(int a, int b){
    if(a > b)
        return a;
    else
        return b;
}

int LCS(char X[], char Y[]){
    int m = strlen(X);
    int n = strlen(Y);

    for(int i = 0; i <= m; i++){
        for(int j = 0; j <= n; j++){
            if(i == 0 || j == 0){
                c[i][j] = 0;
            }
            else if(X[i - 1] == Y[j - 1]){
                c[i][j] = c[i - 1][j - 1] + 1;
            }
            else{
                c[i][j] = max(c[i - 1][j], c[i][j - 1]);
            }

            printf("%d ", c[i][j]);
        }

        printf("\n");
    }

    return c[m][n];
}

void printLCS(char X[], char Y[]){
    int m = strlen(X);
    int n = strlen(Y);

    char lcs[100];
    int index = c[m][n];

    lcs[index] = '\0';

    int i = m;
    int j = n;

    while(i > 0 && j > 0){
        if(X[i - 1] == Y[j - 1]){
            lcs[index - 1] = X[i - 1];
            i--;
            j--;
            index--;
        }
        else if(c[i - 1][j] > c[i][j - 1]){
            i--;
        }
        else{
            j--;
        }
    }

    printf("Longest Common Subsequence: %s\n", lcs);
}

int main(){
    char X[100], Y[100];

    printf("Enter First String: ");
    scanf("%s", X);

    printf("Enter Second String: ");
    scanf("%s", Y);

    int length = LCS(X, Y);

    printf("Length of LCS = %d\n", length);

    printLCS(X, Y);

    return 0;
}
