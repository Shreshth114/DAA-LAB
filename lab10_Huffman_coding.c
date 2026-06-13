#include <stdio.h>
#include <stdlib.h>

int heapsize = 0;
struct node *Q[100];

struct node{
    char ch;
    int freq;
    struct node *left;
    struct node *right;
};


void swap(struct node **a, struct node **b){
    struct node *temp = *a;
    *a = *b;
    *b = temp;
}

void heapifyUp(int i){
    int parent = i / 2;

    while(i > 1 && Q[i]->freq < Q[parent]->freq){
        swap(&Q[i], &Q[parent]);

        i = parent;
        parent = i / 2;
    }
}

void heapifyDown(int i){
    int left = 2 * i;
    int right = 2 * i + 1;
    int smallest = i;

    if(left <= heapsize && Q[left]->freq < Q[smallest]->freq)
        smallest = left;

    if(right <= heapsize && Q[right]->freq < Q[smallest]->freq)
        smallest = right;

    if(smallest != i){
        swap(&Q[smallest], &Q[i]);
        heapifyDown(smallest);
    }
}

void insertQ(struct node *leafnode){
    heapsize++;
    Q[heapsize] = leafnode;

    heapifyUp(heapsize);
}

struct node* extractMin(){
    struct node *min = Q[1];

    swap(&Q[1], &Q[heapsize]);
    heapsize--;

    heapifyDown(1);

    return min;
}

struct node* huffman(char data[], int freq[], int n){

    for(int i = 0; i < n; i++){
        struct node *leafnode = (struct node*)malloc(sizeof(struct node));

        leafnode->ch = data[i];
        leafnode->freq = freq[i];
        leafnode->left = NULL;
        leafnode->right = NULL;

        insertQ(leafnode);
    }

    for(int i = 1; i <= n - 1; i++){
        struct node *x = extractMin();
        struct node *y = extractMin();

        struct node *z = (struct node*)malloc(sizeof(struct node));

        z->ch = '*';
        z->freq = x->freq + y->freq;
        z->left = x;
        z->right = y;

        insertQ(z);
    }

    return extractMin();
}

void printCodes(struct node *root, int code[], int top){        //top measures the current length of the code, code stores the huffman code for that character

    if(root->left){
        code[top] = 0;
        printCodes(root->left, code, top + 1);
    }

    if(root->right){
        code[top] = 1;
        printCodes(root->right, code, top + 1);
    }

    if(root->left == NULL && root->right == NULL){

        printf("%c : ", root->ch);

        for(int i = 0; i < top; i++)
            printf("%d", code[i]);

        printf("\n");
    }
}

int main(){

    char data[] = {'A','B','C','D','E','F'};
    int freq[] = {45,13,12,16,9,5};

    int n = 6;

    struct node *root = huffman(data, freq, n);

    int code[100];
    int top = 0;

    printf("Huffman Codes:\n");

    printCodes(root, code, top);

    return 0;
}
