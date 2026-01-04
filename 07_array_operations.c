#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
    int capacity;
} StaticArray;

void initStaticArray(StaticArray *arr) {
    arr->size = 0;
    arr->capacity = MAX_SIZE;
}

int appendStatic(StaticArray *arr, int value) {
    if (arr->size >= arr->capacity) {
        printf("Array dolu!\n");
        return 0;
    }
    arr->data[arr->size++] = value;
    printf("Eklendi: %d (index: %d)\n", value, arr->size - 1);
    return 1;
}

int insertAtStatic(StaticArray *arr, int index, int value) {
    if (arr->size >= arr->capacity) {
        printf("Array dolu!\n");
        return 0;
    }
    
    if (index < 0 || index > arr->size) {
        printf("Gecersiz index!\n");
        return 0;
    }
    
    for (int i = arr->size; i > index; i--) {
        arr->data[i] = arr->data[i - 1];
    }
    
    arr->data[index] = value;
    arr->size++;
    printf("Index %d'e eklendi: %d\n", index, value);
    return 1;
}

int removeLastStatic(StaticArray *arr) {
    if (arr->size <= 0) {
        printf("Array bos!\n");
        return -1;
    }
    int value = arr->data[--arr->size];
    printf("Sondan silindi: %d\n", value);
    return value;
}

int removeAtStatic(StaticArray *arr, int index) {
    if (arr->size <= 0) {
        printf("Array bos!\n");
        return -1;
    }
    
    if (index < 0 || index >= arr->size) {
        printf("Gecersiz index!\n");
        return -1;
    }
    
    int value = arr->data[index];
    
    for (int i = index; i < arr->size - 1; i++) {
        arr->data[i] = arr->data[i + 1];
    }
    
    arr->size--;
    printf("Index %d'den silindi: %d\n", index, value);
    return value;
}

int removeByValueStatic(StaticArray *arr, int value) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == value) {
            return removeAtStatic(arr, i);
        }
    }
    printf("Deger bulunamadi: %d\n", value);
    return -1;
}

int removeAllByValueStatic(StaticArray *arr, int value) {
    int count = 0;
    int i = 0;
    
    while (i < arr->size) {
        if (arr->data[i] == value) {
            removeAtStatic(arr, i);
            count++;
        } else {
            i++;
        }
    }
    
    printf("Toplam %d adet %d silindi.\n", count, value);
    return count;
}

int getStatic(StaticArray *arr, int index) {
    if (index < 0 || index >= arr->size) {
        printf("Gecersiz index!\n");
        return -1;
    }
    return arr->data[index];
}

int setStatic(StaticArray *arr, int index, int value) {
    if (index < 0 || index >= arr->size) {
        printf("Gecersiz index!\n");
        return 0;
    }
    int oldValue = arr->data[index];
    arr->data[index] = value;
    printf("Index %d guncellendi: %d -> %d\n", index, oldValue, value);
    return 1;
}

int searchStatic(StaticArray *arr, int value) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == value) {
            printf("Deger %d index %d'de bulundu.\n", value, i);
            return i;
        }
    }
    printf("Deger %d bulunamadi.\n", value);
    return -1;
}

void printStaticArray(StaticArray *arr) {
    printf("Array [%d/%d]: [", arr->size, arr->capacity);
    for (int i = 0; i < arr->size; i++) {
        printf("%d", arr->data[i]);
        if (i < arr->size - 1) printf(", ");
    }
    printf("]\n");
}

typedef struct {
    int *data;
    int size;
    int capacity;
} DynamicArray;

void initDynamicArray(DynamicArray *arr, int initialCapacity) {
    arr->data = (int*)malloc(initialCapacity * sizeof(int));
    arr->size = 0;
    arr->capacity = initialCapacity;
    printf("Dinamik array olusturuldu (kapasite: %d)\n", initialCapacity);
}

void resizeDynamic(DynamicArray *arr) {
    int newCapacity = arr->capacity * 2;
    int *newData = (int*)realloc(arr->data, newCapacity * sizeof(int));
    
    if (newData == NULL) {
        printf("Bellek hatasi!\n");
        return;
    }
    
    arr->data = newData;
    arr->capacity = newCapacity;
    printf("Kapasite artirildi: %d -> %d\n", arr->capacity / 2, newCapacity);
}

void appendDynamic(DynamicArray *arr, int value) {
    if (arr->size >= arr->capacity) {
        resizeDynamic(arr);
    }
    arr->data[arr->size++] = value;
    printf("Eklendi: %d\n", value);
}

void insertAtDynamic(DynamicArray *arr, int index, int value) {
    if (index < 0 || index > arr->size) {
        printf("Gecersiz index!\n");
        return;
    }
    
    if (arr->size >= arr->capacity) {
        resizeDynamic(arr);
    }
    
    for (int i = arr->size; i > index; i--) {
        arr->data[i] = arr->data[i - 1];
    }
    
    arr->data[index] = value;
    arr->size++;
    printf("Index %d'e eklendi: %d\n", index, value);
}

int removeLastDynamic(DynamicArray *arr) {
    if (arr->size <= 0) {
        printf("Array bos!\n");
        return -1;
    }
    return arr->data[--arr->size];
}

int removeAtDynamic(DynamicArray *arr, int index) {
    if (index < 0 || index >= arr->size) {
        printf("Gecersiz index!\n");
        return -1;
    }
    
    int value = arr->data[index];
    
    for (int i = index; i < arr->size - 1; i++) {
        arr->data[i] = arr->data[i + 1];
    }
    
    arr->size--;
    printf("Index %d'den silindi: %d\n", index, value);
    return value;
}

void freeDynamicArray(DynamicArray *arr) {
    free(arr->data);
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;
    printf("Dinamik array serbest birakildi.\n");
}

void printDynamicArray(DynamicArray *arr) {
    printf("Dynamic Array [%d/%d]: [", arr->size, arr->capacity);
    for (int i = 0; i < arr->size; i++) {
        printf("%d", arr->data[i]);
        if (i < arr->size - 1) printf(", ");
    }
    printf("]\n");
}

typedef struct {
    int data[MAX_SIZE];
    int size;
} SortedArray;

void initSortedArray(SortedArray *arr) {
    arr->size = 0;
}

int findInsertPosition(SortedArray *arr, int value) {
    int left = 0, right = arr->size - 1;
    
    while (left <= right) {
        int mid = (left + right) / 2;
        if (arr->data[mid] < value) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return left;
}

void insertSorted(SortedArray *arr, int value) {
    if (arr->size >= MAX_SIZE) {
        printf("Array dolu!\n");
        return;
    }
    
    int pos = findInsertPosition(arr, value);
    
    for (int i = arr->size; i > pos; i--) {
        arr->data[i] = arr->data[i - 1];
    }
    
    arr->data[pos] = value;
    arr->size++;
    printf("Sirali eklendi: %d (pozisyon: %d)\n", value, pos);
}

int binarySearch(SortedArray *arr, int value) {
    int left = 0, right = arr->size - 1;
    
    while (left <= right) {
        int mid = (left + right) / 2;
        if (arr->data[mid] == value) {
            printf("Binary Search: %d index %d'de bulundu.\n", value, mid);
            return mid;
        } else if (arr->data[mid] < value) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    printf("Binary Search: %d bulunamadi.\n", value);
    return -1;
}

void printSortedArray(SortedArray *arr) {
    printf("Sorted Array [%d]: [", arr->size);
    for (int i = 0; i < arr->size; i++) {
        printf("%d", arr->data[i]);
        if (i < arr->size - 1) printf(", ");
    }
    printf("]\n");
}

void mergeArrays(int arr1[], int size1, int arr2[], int size2, int result[]) {
    int i = 0, j = 0, k = 0;
    
    while (i < size1 && j < size2) {
        if (arr1[i] <= arr2[j]) {
            result[k++] = arr1[i++];
        } else {
            result[k++] = arr2[j++];
        }
    }
    
    while (i < size1) result[k++] = arr1[i++];
    while (j < size2) result[k++] = arr2[j++];
}

void reverseArray(int arr[], int size) {
    for (int i = 0; i < size / 2; i++) {
        int temp = arr[i];
        arr[i] = arr[size - 1 - i];
        arr[size - 1 - i] = temp;
    }
}

void rotateLeft(int arr[], int size, int positions) {
    positions = positions % size;
    
    int temp[MAX_SIZE];
    for (int i = 0; i < size; i++) {
        temp[i] = arr[(i + positions) % size];
    }
    
    for (int i = 0; i < size; i++) {
        arr[i] = temp[i];
    }
}

void rotateRight(int arr[], int size, int positions) {
    positions = positions % size;
    rotateLeft(arr, size, size - positions);
}

int removeDuplicates(int arr[], int size) {
    if (size <= 1) return size;
    
    int j = 0;
    for (int i = 0; i < size - 1; i++) {
        if (arr[i] != arr[i + 1]) {
            arr[j++] = arr[i];
        }
    }
    arr[j++] = arr[size - 1];
    return j;
}

void printArray(int arr[], int size) {
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("%d", arr[i]);
        if (i < size - 1) printf(", ");
    }
    printf("]\n");
}

int main() {
    printf("=== ARRAY ISLEMLERI ===\n\n");
    
    printf("--- STATIK ARRAY ---\n");
    StaticArray staticArr;
    initStaticArray(&staticArr);
    
    appendStatic(&staticArr, 10);
    appendStatic(&staticArr, 20);
    appendStatic(&staticArr, 30);
    appendStatic(&staticArr, 40);
    printStaticArray(&staticArr);
    
    insertAtStatic(&staticArr, 2, 25);
    printStaticArray(&staticArr);
    
    removeAtStatic(&staticArr, 1);
    printStaticArray(&staticArr);
    
    removeByValueStatic(&staticArr, 25);
    printStaticArray(&staticArr);
    
    setStatic(&staticArr, 0, 100);
    printStaticArray(&staticArr);
    
    searchStatic(&staticArr, 30);
    searchStatic(&staticArr, 50);
    
    printf("\n--- DINAMIK ARRAY ---\n");
    DynamicArray dynArr;
    initDynamicArray(&dynArr, 4);
    
    for (int i = 1; i <= 10; i++) {
        appendDynamic(&dynArr, i * 10);
        printDynamicArray(&dynArr);
    }
    
    removeAtDynamic(&dynArr, 5);
    printDynamicArray(&dynArr);
    
    freeDynamicArray(&dynArr);
    
    printf("\n--- SIRALI ARRAY ---\n");
    SortedArray sortedArr;
    initSortedArray(&sortedArr);
    
    int values[] = {50, 20, 80, 10, 60, 30, 90, 40, 70};
    int n = sizeof(values) / sizeof(values[0]);
    
    printf("Ekleme sirasi: ");
    for (int i = 0; i < n; i++) printf("%d ", values[i]);
    printf("\n\n");
    
    for (int i = 0; i < n; i++) {
        insertSorted(&sortedArr, values[i]);
        printSortedArray(&sortedArr);
    }
    
    binarySearch(&sortedArr, 60);
    binarySearch(&sortedArr, 55);
    
    printf("\n--- EKSTRA ISLEMLER ---\n");
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8};
    int size = 8;
    
    printf("Orijinal: ");
    printArray(arr, size);
    
    reverseArray(arr, size);
    printf("Ters: ");
    printArray(arr, size);
    
    reverseArray(arr, size);
    rotateLeft(arr, size, 3);
    printf("3 sola dondurme: ");
    printArray(arr, size);
    
    rotateRight(arr, size, 3);
    printf("Geri alindi: ");
    printArray(arr, size);
    
    int dupArr[] = {1, 1, 2, 2, 2, 3, 4, 4, 5};
    int dupSize = 9;
    printf("\nTekrarli: ");
    printArray(dupArr, dupSize);
    
    int newSize = removeDuplicates(dupArr, dupSize);
    printf("Tekrar kaldirildi: ");
    printArray(dupArr, newSize);
    
    return 0;
}
