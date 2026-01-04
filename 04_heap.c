#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} MaxHeap;

void initMaxHeap(MaxHeap *h) {
    h->size = 0;
}

void swapInt(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void maxHeapifyUp(MaxHeap *h, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (h->data[parent] < h->data[index]) {
            swapInt(&h->data[parent], &h->data[index]);
            index = parent;
        } else {
            break;
        }
    }
}

void maxHeapifyDown(MaxHeap *h, int index) {
    while (1) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        
        if (left < h->size && h->data[left] > h->data[largest])
            largest = left;
        if (right < h->size && h->data[right] > h->data[largest])
            largest = right;
        
        if (largest != index) {
            swapInt(&h->data[index], &h->data[largest]);
            index = largest;
        } else {
            break;
        }
    }
}

void maxHeapInsert(MaxHeap *h, int value) {
    if (h->size >= MAX_SIZE) {
        printf("Heap dolu!\n");
        return;
    }
    
    h->data[h->size] = value;
    maxHeapifyUp(h, h->size);
    h->size++;
    printf("Eklendi: %d\n", value);
}

int maxHeapExtract(MaxHeap *h) {
    if (h->size <= 0) {
        printf("Heap bos!\n");
        return INT_MIN;
    }
    
    int max = h->data[0];
    h->data[0] = h->data[h->size - 1];
    h->size--;
    maxHeapifyDown(h, 0);
    
    return max;
}

int maxHeapPeek(MaxHeap *h) {
    if (h->size <= 0) return INT_MIN;
    return h->data[0];
}

void printMaxHeap(MaxHeap *h) {
    printf("Max Heap: [");
    for (int i = 0; i < h->size; i++) {
        printf("%d", h->data[i]);
        if (i < h->size - 1) printf(", ");
    }
    printf("]\n");
}

void printMaxHeapTree(MaxHeap *h) {
    if (h->size == 0) {
        printf("Heap bos!\n");
        return;
    }
    
    printf("\nMax Heap Agac Gosterimi:\n");
    int level = 0;
    int levelSize = 1;
    int index = 0;
    
    while (index < h->size) {
        for (int s = 0; s < (1 << (4 - level)) - 1; s++) printf("  ");
        
        for (int i = 0; i < levelSize && index < h->size; i++) {
            printf("%3d", h->data[index++]);
            for (int s = 0; s < (1 << (5 - level)) - 1; s++) printf(" ");
        }
        printf("\n");
        
        level++;
        levelSize *= 2;
    }
    printf("\n");
}

typedef struct {
    int data[MAX_SIZE];
    int size;
} MinHeap;

void initMinHeap(MinHeap *h) {
    h->size = 0;
}

void minHeapifyUp(MinHeap *h, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (h->data[parent] > h->data[index]) {
            swapInt(&h->data[parent], &h->data[index]);
            index = parent;
        } else {
            break;
        }
    }
}

void minHeapifyDown(MinHeap *h, int index) {
    while (1) {
        int smallest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        
        if (left < h->size && h->data[left] < h->data[smallest])
            smallest = left;
        if (right < h->size && h->data[right] < h->data[smallest])
            smallest = right;
        
        if (smallest != index) {
            swapInt(&h->data[index], &h->data[smallest]);
            index = smallest;
        } else {
            break;
        }
    }
}

void minHeapInsert(MinHeap *h, int value) {
    if (h->size >= MAX_SIZE) {
        printf("Heap dolu!\n");
        return;
    }
    
    h->data[h->size] = value;
    minHeapifyUp(h, h->size);
    h->size++;
    printf("Eklendi: %d\n", value);
}

int minHeapExtract(MinHeap *h) {
    if (h->size <= 0) {
        printf("Heap bos!\n");
        return INT_MAX;
    }
    
    int min = h->data[0];
    h->data[0] = h->data[h->size - 1];
    h->size--;
    minHeapifyDown(h, 0);
    
    return min;
}

int minHeapPeek(MinHeap *h) {
    if (h->size <= 0) return INT_MAX;
    return h->data[0];
}

void printMinHeap(MinHeap *h) {
    printf("Min Heap: [");
    for (int i = 0; i < h->size; i++) {
        printf("%d", h->data[i]);
        if (i < h->size - 1) printf(", ");
    }
    printf("]\n");
}

void printMinHeapTree(MinHeap *h) {
    if (h->size == 0) {
        printf("Heap bos!\n");
        return;
    }
    
    printf("\nMin Heap Agac Gosterimi:\n");
    int level = 0;
    int levelSize = 1;
    int index = 0;
    
    while (index < h->size) {
        for (int s = 0; s < (1 << (4 - level)) - 1; s++) printf("  ");
        
        for (int i = 0; i < levelSize && index < h->size; i++) {
            printf("%3d", h->data[index++]);
            for (int s = 0; s < (1 << (5 - level)) - 1; s++) printf(" ");
        }
        printf("\n");
        
        level++;
        levelSize *= 2;
    }
    printf("\n");
}

void heapSort(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        int index = i;
        while (1) {
            int largest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            
            if (left < n && arr[left] > arr[largest])
                largest = left;
            if (right < n && arr[right] > arr[largest])
                largest = right;
            
            if (largest != index) {
                swapInt(&arr[index], &arr[largest]);
                index = largest;
            } else {
                break;
            }
        }
    }
    
    for (int i = n - 1; i > 0; i--) {
        swapInt(&arr[0], &arr[i]);
        
        int index = 0;
        while (1) {
            int largest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            
            if (left < i && arr[left] > arr[largest])
                largest = left;
            if (right < i && arr[right] > arr[largest])
                largest = right;
            
            if (largest != index) {
                swapInt(&arr[index], &arr[largest]);
                index = largest;
            } else {
                break;
            }
        }
    }
}

typedef struct {
    int data;
    int priority;
} PQElement;

typedef struct {
    PQElement elements[MAX_SIZE];
    int size;
} PriorityQueue;

void initPQ(PriorityQueue *pq) {
    pq->size = 0;
}

void pqInsert(PriorityQueue *pq, int data, int priority) {
    if (pq->size >= MAX_SIZE) return;
    
    pq->elements[pq->size].data = data;
    pq->elements[pq->size].priority = priority;
    
    int i = pq->size;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (pq->elements[parent].priority < pq->elements[i].priority) {
            PQElement temp = pq->elements[parent];
            pq->elements[parent] = pq->elements[i];
            pq->elements[i] = temp;
            i = parent;
        } else {
            break;
        }
    }
    pq->size++;
}

PQElement pqExtract(PriorityQueue *pq) {
    PQElement result = pq->elements[0];
    pq->elements[0] = pq->elements[pq->size - 1];
    pq->size--;
    
    int i = 0;
    while (1) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        
        if (left < pq->size && pq->elements[left].priority > pq->elements[largest].priority)
            largest = left;
        if (right < pq->size && pq->elements[right].priority > pq->elements[largest].priority)
            largest = right;
        
        if (largest != i) {
            PQElement temp = pq->elements[i];
            pq->elements[i] = pq->elements[largest];
            pq->elements[largest] = temp;
            i = largest;
        } else {
            break;
        }
    }
    
    return result;
}

int main() {
    printf("=== MAX HEAP ve MIN HEAP ===\n\n");
    
    printf("--- MAX HEAP DEMO ---\n");
    MaxHeap maxH;
    initMaxHeap(&maxH);
    
    int values[] = {10, 20, 15, 30, 40, 50, 5, 25};
    int n = sizeof(values) / sizeof(values[0]);
    
    printf("Elemanlar ekleniyor...\n");
    for (int i = 0; i < n; i++) {
        maxHeapInsert(&maxH, values[i]);
    }
    
    printMaxHeap(&maxH);
    printMaxHeapTree(&maxH);
    
    printf("Maksimum eleman: %d\n", maxHeapPeek(&maxH));
    
    printf("\nElemanlar cikariliyor (buyukten kucuge):\n");
    while (maxH.size > 0) {
        printf("%d ", maxHeapExtract(&maxH));
    }
    printf("\n");
    
    printf("\n--- MIN HEAP DEMO ---\n");
    MinHeap minH;
    initMinHeap(&minH);
    
    printf("Elemanlar ekleniyor...\n");
    for (int i = 0; i < n; i++) {
        minHeapInsert(&minH, values[i]);
    }
    
    printMinHeap(&minH);
    printMinHeapTree(&minH);
    
    printf("Minimum eleman: %d\n", minHeapPeek(&minH));
    
    printf("\nElemanlar cikariliyor (kucukten buyuge):\n");
    while (minH.size > 0) {
        printf("%d ", minHeapExtract(&minH));
    }
    printf("\n");
    
    printf("\n--- HEAP SORT DEMO ---\n");
    int arr[] = {64, 34, 25, 12, 22, 11, 90, 5};
    int arrSize = sizeof(arr) / sizeof(arr[0]);
    
    printf("Siralama oncesi: ");
    for (int i = 0; i < arrSize; i++) printf("%d ", arr[i]);
    printf("\n");
    
    heapSort(arr, arrSize);
    
    printf("Siralama sonrasi: ");
    for (int i = 0; i < arrSize; i++) printf("%d ", arr[i]);
    printf("\n");
    
    printf("\n--- PRIORITY QUEUE DEMO ---\n");
    PriorityQueue pq;
    initPQ(&pq);
    
    printf("Gorevler ekleniyor...\n");
    pqInsert(&pq, 1, 3);
    pqInsert(&pq, 2, 1);
    pqInsert(&pq, 3, 5);
    pqInsert(&pq, 4, 2);
    
    printf("Gorevler oncelik sirasina gore:\n");
    while (pq.size > 0) {
        PQElement e = pqExtract(&pq);
        printf("Gorev %d (Oncelik: %d)\n", e.data, e.priority);
    }
    
    return 0;
}
