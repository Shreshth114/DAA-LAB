// 2T(n/2) + n  in best/avg case : so O(nlogn)
// T(n-1) + n   in worst case(pivot beomes smallest/largest every time) : so O(n^2)
//in aobve both cases , if n=1 then c or 1 is the TC

// for dry run : take 5 2 7 1 4 6 3

#include <stdio.h>
#include <time.h>
#include <stdlib.h>

void swap(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(int a[], int low, int high){
    int pivot = a[low];
    int i = low + 1;
    int j = high;

    while(i <= j){
        while(i <= high && a[i] <= pivot)
            i++;

        while(a[j] > pivot)
            j--;

        if(i < j)  swap(&a[i], &a[j]);
    }
    
    swap(&a[j], &a[low]);
    return j;
}


int RandomPartition(int a[], int low, int high){
    int randomIndex = low + rand() % (high - low + 1);

    swap(&a[randomIndex], &a[low]);

    return partition(a, low, high);
}


void Qsort(int a[], int low, int high){
    if(low < high){
        int j = RandomPartition(a, low, high);
        Qsort(a, low, j - 1);
        Qsort(a, j + 1, high);
    }
}

int main(){
    int a[10000], n;

    clock_t start, end;

    srand(time(0));

    printf("Enter size n:\n");
    scanf("%d", &n);

    printf("\nRandomly Generated Inputs:\n");

    for(int i = 0; i < n; i++)
    {
        a[i] = rand() % 1000;
        printf("%d ", a[i]);
    }

    start = clock();

    Qsort(a, 0, n - 1);

    end = clock();

    printf("\nRandom Quick Sort List:\n");

    for(int i = 0; i < n; i++)
        printf("%d ", a[i]);

    double gaptime = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nRandom QuickSort Time: %lf seconds", gaptime);

    return 0;
}
