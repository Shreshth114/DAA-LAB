#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void countSort(int a[], int n, int k){

    int B[n + 1];
    int c[k + 1];

    for(int i = 0; i <= k; i++)    c[i] = 0;
    for(int i = 1; i <= n; i++)    c[a[i]] = c[a[i]] + 1;
    for(int i = 1; i <= k; i++)    c[i] = c[i] + c[i - 1];
    for(int i = n; i >= 1; i--)    B[--c[a[i]]] = a[i];
    for(int i = 1; i <= n; i++)    a[i] = B[i];


    //or 

    // for(int i=0;i<=k;i++)    c[i]=0;

    // for(int i=0;i<n;i++)    c[a[i]]++;

    // for(int i=1;i<=k;i++)    c[i]+=c[i-1];

    // for(int i=n-1;i>=0;i--)    B[--c[a[i]]]=a[i];

    // for(int i=0;i<n;i++)    a[i]=B[i]; 
}


int main(){
    int a[10000];
    int n;

    clock_t start, end;

    printf("\nEnter n: ");
    scanf("%d", &n);

    printf("\nRandomly Generated Inputs:\n");

    for(int i = 1; i <= n; i++){
        a[i] = rand() % 100;
        
        printf("%d ", a[i]);
    }

    int max = a[1];

    for(int i = 2; i <= n; i++){
        if(a[i] > max)
            max = a[i];
    }

    start = clock();

    countSort(a, n, max);

    end = clock();

    printf("\nSorted List:\n");

    for(int j = 1; j <= n; j++)
        printf("%d ", a[j]);

    float gap = (float)(end - start) / CLOCKS_PER_SEC;

    printf("\nAlgorithm Time: %f", gap);

    return 0;
}
