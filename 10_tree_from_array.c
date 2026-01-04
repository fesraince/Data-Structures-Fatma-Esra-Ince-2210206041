#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 100
#define EMPTY -999999

typedef struct {
    int data[MAX_SIZE];
    int size;
    int capacity;
} ArrayTree;

void initArrayTree(ArrayTree *tree) {
    tree->size = 0;
    tree->capacity = MAX_SIZE;
    for (int i = 0; i < MAX_SIZE; i++) {
        tree->data[i] = EMPTY;
    }
}

int getLeftChildIndex(int index) { return 2 * index + 1; }
int getRightChildIndex(int index) { return 2 * index + 2; }
int getParentIndex(int index) { return (index - 1) / 2; }

int hasLeftChild(ArrayTree *tree, int index) {
    return getLeftChildIndex(index) < tree->capacity && 
           tree->data[getLeftChildIndex(index)] != EMPTY;
}

int hasRightChild(ArrayTree *tree, int index) {
    return getRightChildIndex(index) < tree->capacity && 
           tree->data[getRightChildIndex(index)] != EMPTY;
}

int hasParent(int index) { return index > 0; }

int leftChild(ArrayTree *tree, int index) {
    return tree->data[getLeftChildIndex(index)];
}

int rightChild(ArrayTree *tree, int index) {
    return tree->data[getRightChildIndex(index)];
}

int parent(ArrayTree *tree, int index) {
    return tree->data[getParentIndex(index)];
}

void setRoot(ArrayTree *tree, int value) {
    tree->data[0] = value;
    if (tree->size == 0) tree->size = 1;
    printf("Root eklendi: %d\n", value);
}

int setLeftChild(ArrayTree *tree, int parentIndex, int value) {
    int leftIndex = getLeftChildIndex(parentIndex);
    if (leftIndex >= tree->capacity) {
        printf("Kapasite yetersiz!\n");
        return 0;
    }
    if (tree->data[parentIndex] == EMPTY) {
        printf("Parent yok!\n");
        return 0;
    }
    
    tree->data[leftIndex] = value;
    if (leftIndex >= tree->size) tree->size = leftIndex + 1;
    printf("Sol cocuk eklendi: %d (index: %d, parent: %d)\n", 
           value, leftIndex, tree->data[parentIndex]);
    return 1;
}

int setRightChild(ArrayTree *tree, int parentIndex, int value) {
    int rightIndex = getRightChildIndex(parentIndex);
    if (rightIndex >= tree->capacity) {
        printf("Kapasite yetersiz!\n");
        return 0;
    }
    if (tree->data[parentIndex] == EMPTY) {
        printf("Parent yok!\n");
        return 0;
    }
    
    tree->data[rightIndex] = value;
    if (rightIndex >= tree->size) tree->size = rightIndex + 1;
    printf("Sag cocuk eklendi: %d (index: %d, parent: %d)\n", 
           value, rightIndex, tree->data[parentIndex]);
    return 1;
}

void insertLevelOrder(ArrayTree *tree, int value) {
    for (int i = 0; i < tree->capacity; i++) {
        if (tree->data[i] == EMPTY) {
            tree->data[i] = value;
            if (i >= tree->size) tree->size = i + 1;
            printf("Level-order eklendi: %d (index: %d)\n", value, i);
            return;
        }
    }
    printf("Tree dolu!\n");
}

int deleteNode(ArrayTree *tree, int index) {
    if (index >= tree->capacity || tree->data[index] == EMPTY) {
        printf("Node bulunamadi!\n");
        return 0;
    }
    
    if (hasLeftChild(tree, index)) {
        deleteNode(tree, getLeftChildIndex(index));
    }
    if (hasRightChild(tree, index)) {
        deleteNode(tree, getRightChildIndex(index));
    }
    
    int value = tree->data[index];
    tree->data[index] = EMPTY;
    printf("Silindi: %d (index: %d)\n", value, index);
    return 1;
}

void preorderTraversal(ArrayTree *tree, int index) {
    if (index >= tree->capacity || tree->data[index] == EMPTY) return;
    
    printf("%d ", tree->data[index]);
    preorderTraversal(tree, getLeftChildIndex(index));
    preorderTraversal(tree, getRightChildIndex(index));
}

void inorderTraversal(ArrayTree *tree, int index) {
    if (index >= tree->capacity || tree->data[index] == EMPTY) return;
    
    inorderTraversal(tree, getLeftChildIndex(index));
    printf("%d ", tree->data[index]);
    inorderTraversal(tree, getRightChildIndex(index));
}

void postorderTraversal(ArrayTree *tree, int index) {
    if (index >= tree->capacity || tree->data[index] == EMPTY) return;
    
    postorderTraversal(tree, getLeftChildIndex(index));
    postorderTraversal(tree, getRightChildIndex(index));
    printf("%d ", tree->data[index]);
}

void levelOrderTraversal(ArrayTree *tree) {
    printf("Level-order: ");
    for (int i = 0; i < tree->capacity; i++) {
        if (tree->data[i] != EMPTY) {
            printf("%d ", tree->data[i]);
        }
    }
    printf("\n");
}

void levelOrderByLevel(ArrayTree *tree) {
    if (tree->data[0] == EMPTY) {
        printf("Tree bos!\n");
        return;
    }
    
    printf("\nLevel-order (Seviye Seviye):\n");
    
    int level = 0;
    int index = 0;
    
    while (index < tree->capacity) {
        int levelSize = 1 << level;
        int hasContent = 0;
        
        for (int i = 0; i < levelSize && (index + i) < tree->capacity; i++) {
            if (tree->data[index + i] != EMPTY) {
                hasContent = 1;
                break;
            }
        }
        
        if (!hasContent) break;
        
        printf("Seviye %d: ", level);
        for (int i = 0; i < levelSize && (index + i) < tree->capacity; i++) {
            if (tree->data[index + i] != EMPTY) {
                printf("%d ", tree->data[index + i]);
            } else {
                printf("_ ");
            }
        }
        printf("\n");
        
        index += levelSize;
        level++;
    }
}

int getHeight(ArrayTree *tree, int index) {
    if (index >= tree->capacity || tree->data[index] == EMPTY) {
        return 0;
    }
    
    int leftHeight = getHeight(tree, getLeftChildIndex(index));
    int rightHeight = getHeight(tree, getRightChildIndex(index));
    
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

int countNodes(ArrayTree *tree, int index) {
    if (index >= tree->capacity || tree->data[index] == EMPTY) {
        return 0;
    }
    
    return 1 + countNodes(tree, getLeftChildIndex(index)) + 
               countNodes(tree, getRightChildIndex(index));
}

int countLeaves(ArrayTree *tree, int index) {
    if (index >= tree->capacity || tree->data[index] == EMPTY) {
        return 0;
    }
    
    if (!hasLeftChild(tree, index) && !hasRightChild(tree, index)) {
        return 1;
    }
    
    return countLeaves(tree, getLeftChildIndex(index)) + 
           countLeaves(tree, getRightChildIndex(index));
}

int searchTree(ArrayTree *tree, int value) {
    for (int i = 0; i < tree->capacity; i++) {
        if (tree->data[i] == value) {
            return i;
        }
    }
    return -1;
}

void printTreeVisual(ArrayTree *tree) {
    if (tree->data[0] == EMPTY) {
        printf("Tree bos!\n");
        return;
    }
    
    int height = getHeight(tree, 0);
    printf("\n=== TREE GORSELI (Yukseklik: %d) ===\n\n", height);
    
    int maxWidth = (1 << height) * 4;
    
    int level = 0;
    int index = 0;
    
    while (level < height) {
        int levelNodes = 1 << level;
        int spacing = maxWidth / (levelNodes + 1);
        
        for (int i = 0; i < levelNodes && (index + i) < tree->capacity; i++) {
            int spaces = (i == 0) ? spacing - 2 : spacing * 2 - 3;
            for (int s = 0; s < spaces; s++) printf(" ");
            
            if (tree->data[index + i] != EMPTY) {
                printf("%3d", tree->data[index + i]);
            } else {
                printf("   ");
            }
        }
        printf("\n");
        
        if (level < height - 1) {
            for (int i = 0; i < levelNodes && (index + i) < tree->capacity; i++) {
                int spaces = (i == 0) ? spacing - 2 : spacing * 2 - 3;
                for (int s = 0; s < spaces - 1; s++) printf(" ");
                
                if (tree->data[index + i] != EMPTY) {
                    int leftIdx = getLeftChildIndex(index + i);
                    int rightIdx = getRightChildIndex(index + i);
                    
                    if (leftIdx < tree->capacity && tree->data[leftIdx] != EMPTY) {
                        printf("/");
                    } else {
                        printf(" ");
                    }
                    printf("   ");
                    if (rightIdx < tree->capacity && tree->data[rightIdx] != EMPTY) {
                        printf("\\");
                    } else {
                        printf(" ");
                    }
                } else {
                    printf("     ");
                }
            }
            printf("\n");
        }
        
        index += levelNodes;
        level++;
    }
}

void printArrayRepresentation(ArrayTree *tree) {
    printf("\nArray Gosterimi:\n");
    printf("Index:  ");
    for (int i = 0; i < 15 && i < tree->capacity; i++) {
        printf("%4d", i);
    }
    printf("\nDeger:  ");
    for (int i = 0; i < 15 && i < tree->capacity; i++) {
        if (tree->data[i] != EMPTY) {
            printf("%4d", tree->data[i]);
        } else {
            printf("   -");
        }
    }
    printf("\n");
    
    printf("\nIndex formulleri:\n");
    printf("Left child(i)  = 2*i + 1\n");
    printf("Right child(i) = 2*i + 2\n");
    printf("Parent(i)      = (i-1) / 2\n");
}

void sortedArrayToBSTUtil(int arr[], int start, int end, ArrayTree *tree, int treeIndex) {
    if (start > end) return;
    
    int mid = (start + end) / 2;
    
    if (treeIndex < tree->capacity) {
        tree->data[treeIndex] = arr[mid];
        if (treeIndex >= tree->size) tree->size = treeIndex + 1;
    }
    
    sortedArrayToBSTUtil(arr, start, mid - 1, tree, getLeftChildIndex(treeIndex));
    sortedArrayToBSTUtil(arr, mid + 1, end, tree, getRightChildIndex(treeIndex));
}

void sortedArrayToBST(int arr[], int n, ArrayTree *tree) {
    initArrayTree(tree);
    sortedArrayToBSTUtil(arr, 0, n - 1, tree, 0);
}

void createTreeFromLevelOrder(int arr[], int n, ArrayTree *tree) {
    initArrayTree(tree);
    
    for (int i = 0; i < n; i++) {
        tree->data[i] = arr[i];
    }
    tree->size = n;
    
    printf("Level-order array'den tree olusturuldu.\n");
}

int isCompleteBinaryTree(ArrayTree *tree) {
    if (tree->data[0] == EMPTY) return 1;
    
    int foundEmpty = 0;
    
    for (int i = 0; i < tree->capacity; i++) {
        if (tree->data[i] == EMPTY) {
            foundEmpty = 1;
        } else if (foundEmpty) {
            return 0;
        }
    }
    
    return 1;
}

void printTreeInfo(ArrayTree *tree) {
    printf("\n=== TREE BILGISI ===\n");
    printf("Yukseklik: %d\n", getHeight(tree, 0));
    printf("Node sayisi: %d\n", countNodes(tree, 0));
    printf("Yaprak sayisi: %d\n", countLeaves(tree, 0));
    printf("Complete Binary Tree: %s\n", isCompleteBinaryTree(tree) ? "EVET" : "HAYIR");
    
    printf("\nTraversal'lar:\n");
    printf("Pre-order:  "); preorderTraversal(tree, 0); printf("\n");
    printf("In-order:   "); inorderTraversal(tree, 0); printf("\n");
    printf("Post-order: "); postorderTraversal(tree, 0); printf("\n");
    levelOrderTraversal(tree);
    
    printArrayRepresentation(tree);
    levelOrderByLevel(tree);
    printTreeVisual(tree);
}

int main() {
    printf("=== ARRAY ILE TREE OLUSTURMA ===\n\n");
    
    printf("--- MANUEL TREE OLUSTURMA ---\n");
    ArrayTree tree1;
    initArrayTree(&tree1);
    
    setRoot(&tree1, 1);
    setLeftChild(&tree1, 0, 2);
    setRightChild(&tree1, 0, 3);
    setLeftChild(&tree1, 1, 4);
    setRightChild(&tree1, 1, 5);
    setLeftChild(&tree1, 2, 6);
    setRightChild(&tree1, 2, 7);
    
    printTreeInfo(&tree1);
    
    printf("\n--- LEVEL-ORDER EKLEME ---\n");
    ArrayTree tree2;
    initArrayTree(&tree2);
    
    int values[] = {10, 20, 30, 40, 50, 60, 70};
    int n = sizeof(values) / sizeof(values[0]);
    
    printf("Elemanlar: ");
    for (int i = 0; i < n; i++) printf("%d ", values[i]);
    printf("\n\n");
    
    for (int i = 0; i < n; i++) {
        insertLevelOrder(&tree2, values[i]);
    }
    
    printTreeInfo(&tree2);
    
    printf("\n--- SORTED ARRAY'DEN BST ---\n");
    ArrayTree tree3;
    int sortedArr[] = {1, 2, 3, 4, 5, 6, 7};
    int sortedN = sizeof(sortedArr) / sizeof(sortedArr[0]);
    
    printf("Sorted array: ");
    for (int i = 0; i < sortedN; i++) printf("%d ", sortedArr[i]);
    printf("\n\n");
    
    sortedArrayToBST(sortedArr, sortedN, &tree3);
    printTreeInfo(&tree3);
    
    printf("\n--- LEVEL-ORDER ARRAY'DEN TREE ---\n");
    ArrayTree tree4;
    int levelArr[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45};
    int levelN = sizeof(levelArr) / sizeof(levelArr[0]);
    
    printf("Level-order array: ");
    for (int i = 0; i < levelN; i++) printf("%d ", levelArr[i]);
    printf("\n\n");
    
    createTreeFromLevelOrder(levelArr, levelN, &tree4);
    printTreeInfo(&tree4);
    
    printf("\n--- ARAMA ---\n");
    int searchVal = 40;
    int foundIndex = searchTree(&tree4, searchVal);
    if (foundIndex != -1) {
        printf("%d bulundu, index: %d\n", searchVal, foundIndex);
        if (hasParent(foundIndex)) {
            printf("Parent: %d\n", parent(&tree4, foundIndex));
        }
        if (hasLeftChild(&tree4, foundIndex)) {
            printf("Sol cocuk: %d\n", leftChild(&tree4, foundIndex));
        }
        if (hasRightChild(&tree4, foundIndex)) {
            printf("Sag cocuk: %d\n", rightChild(&tree4, foundIndex));
        }
    }
    
    printf("\n--- SILME ---\n");
    printf("Node 30 (index 1) ve alt agaci siliniyor...\n");
    deleteNode(&tree4, 1);
    printTreeInfo(&tree4);
    
    return 0;
}
