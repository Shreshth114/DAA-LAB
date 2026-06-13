#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void merge(int a[], int low, int mid, int high){
    int temp[10000];
    int i = low;
    int j = mid + 1;
    int k = low;

    while(i <= mid && j <= high){
        if(a[i] < a[j])
            temp[k++] = a[i++];
        else
            temp[k++] = a[j++];
    }
    
    while(i <= mid)
        temp[k++] = a[i++];

    while(j <= high)
        temp[k++] = a[j++];

    for(k = low; k <= high; k++)
        a[k] = temp[k];
}


void divide(int a[], int low, int high){
    if(low < high){
        int mid = (low + high) / 2;
        divide(a, low, mid);
        divide(a, mid + 1, high);
        merge(a, low, mid, high);
    }
}


int main(){
    int a[10000], n;

    clock_t start, end;

    srand(time(0));

    printf("Enter n:\n");
    scanf("%d", &n);

    printf("Randomly entered items:\n");

    for(int i = 0; i < n; i++){
        a[i] = rand() % 1000;
        printf("%d ", a[i]);
    }

    start = clock();

    divide(a, 0, n - 1);

    end = clock();

    printf("\nSorted customer Id:\n");

    for(int i = 0; i < n; i++)
        printf("%d ", a[i]);

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nMerge sort algorithm time = %lf seconds", time_taken);

    return 0;
}
