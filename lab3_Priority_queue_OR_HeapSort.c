//Height of a binary heap = log₂n
// heapifyUp()    = O(log n)
// heapifyDown()  = O(log n)
// insert()       = O(log n)
// extractMax()   = O(log n)
// peek()         = O(1)
// display()      = O(n)

// Space Complexity = O(n)

// At every step we move to the parent (or child),
// so the problem size becomes n/2.
// T(n) = T(n/2) + 1
// => T(n) = O(log n) in all cases for HeapSort or priority queue

#include<stdio.h>

int heapsize = 0;
int a[100];

void swap(int *x, int *y){
    int temp = *x;
    *x = *y;
    *y = temp;
}

void heapifyUp(int i){
    int parent = i / 2;

    while(i > 1 && a[i] > a[parent]){
        swap(&a[i], &a[parent]);

        i = parent;
        parent = i / 2;
    }
}

void heapifyDown(int i){
    int left = 2 * i;
    int right = 2 * i + 1;
    int largest = i;

    // compare left child
    if(left <= heapsize && a[left] > a[largest])
        largest = left;

    // compare right child
    if(right <= heapsize && a[right] > a[largest])
        largest = right;

    // swap if needed
    if(largest != i){
        swap(&a[largest], &a[i]);
        heapifyDown(largest);
    }
}


void insert(int i){
    heapsize++;
    a[heapsize] = i;

    heapifyUp(heapsize);
}

int extractMax(){

    int max = a[1];             // root contains maximum element
    swap(&a[1], &a[heapsize]);      // move last element to root
    heapsize--;

    heapifyDown(1);             // restore heap
    return max;
}

int peek(){
    return a[1];
}

void display(){
    printf("\nMax heap items:\n");

    for(int i = 1; i <= heapsize; i++)
        printf("%d ", a[i]);
}

int main(){
    insert(40);
    insert(20);
    insert(60);
    insert(70);
    insert(30);
    insert(100);
    insert(200);

    printf("\nPeek item: %d", peek());

    display();

    printf("\nDelete highest priority item: %d", extractMax());
    display();

    printf("\nDelete highest priority item: %d", extractMax());
    display();

    printf("\nDelete highest priority item: %d", extractMax());
    display();

    return 0;
}
