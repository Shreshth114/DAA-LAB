#include <stdio.h>

// Swap utility
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Insertion sort (for small groups)
void sort(int A[], int low, int high) {
    for (int i = low + 1; i <= high; i++) {
        int key = A[i];
        int j = i - 1;

        while (j >= low && A[j] > key) {
            A[j + 1] = A[j];
            j--;
        }

        A[j + 1] = key;
    }
}

// Find median of a group
int findMedian(int A[], int low, int n) {
    sort(A, low, low + n - 1);
    return A[low + n / 2];
}

// Partition
int partition(int A[], int low, int high, int pivot) {
    int i, j;

    // Move pivot to first position
    for (i = low; i <= high; i++) {
        if (A[i] == pivot) {
            swap(&A[i], &A[low]);
            break;
        }
    }

    pivot = A[low];
    i = low + 1;
    j = high;

    while (i <= j) {
        while (i <= high && A[i] <= pivot)
            i++;

        while (j >= low && A[j] > pivot)
            j--;

        if (i < j)
            swap(&A[i], &A[j]);
    }

    swap(&A[low], &A[j]);
    return j;
}

// Median of Medians Selection Algorithm
int select(int A[], int low, int high, int i) {

    if (low == high)
        return A[low];

    int n = high - low + 1;

    int numGroups = (n + 4) / 5;
    int medians[numGroups];

    // Step 1: Find medians of groups
    for (int j = 0; j < numGroups; j++) {

        int start = low + j * 5;
        int size = 5;

        if (start + 5 > high + 1)
            size = high - start + 1;

        medians[j] = findMedian(A, start, size);
    }

    // Step 2: Find median of medians
    int pivot;

    if (numGroups == 1)
        pivot = medians[0];
    else
        pivot = select(medians, 0, numGroups - 1,
                       (numGroups + 1) / 2);

    // Step 3: Partition around pivot
    int q = partition(A, low, high, pivot);

    int k = q - low + 1;

    // Step 4: Recurse
    if (i == k)
        return A[q];

    else if (i < k)
        return select(A, low, q - 1, i);

    else
        return select(A, q + 1, high, i - k);
}

// Driver
int main() {

    int a[] = {7, 3, 5, 12, 4, 19, 26};

    int n = sizeof(a) / sizeof(a[0]);

    int i = (n + 1) / 2;   // Median position

    int median = select(a, 0, n - 1, i);

    printf("Median waiting time = %d\n", median);

    return 0;
}
