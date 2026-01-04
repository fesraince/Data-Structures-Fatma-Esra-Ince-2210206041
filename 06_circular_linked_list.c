#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *tail;
    int size;
} CircularLinkedList;

Node* createNode(int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Bellek hatasi!\n");
        return NULL;
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void initList(CircularLinkedList *list) {
    list->tail = NULL;
    list->size = 0;
}

Node* getHead(CircularLinkedList *list) {
    if (list->tail == NULL) return NULL;
    return list->tail->next;
}

void insertAtHead(CircularLinkedList *list, int data) {
    Node *newNode = createNode(data);
    if (newNode == NULL) return;
    
    if (list->tail == NULL) {
        newNode->next = newNode;
        list->tail = newNode;
    } else {
        newNode->next = list->tail->next;
        list->tail->next = newNode;
    }
    list->size++;
    printf("Basa eklendi: %d\n", data);
}

void insertAtTail(CircularLinkedList *list, int data) {
    Node *newNode = createNode(data);
    if (newNode == NULL) return;
    
    if (list->tail == NULL) {
        newNode->next = newNode;
        list->tail = newNode;
    } else {
        newNode->next = list->tail->next;
        list->tail->next = newNode;
        list->tail = newNode;
    }
    list->size++;
    printf("Sona eklendi: %d\n", data);
}

void insertAtPosition(CircularLinkedList *list, int data, int position) {
    if (position < 0 || position > list->size) {
        printf("Gecersiz pozisyon!\n");
        return;
    }
    
    if (position == 0) {
        insertAtHead(list, data);
        return;
    }
    
    if (position == list->size) {
        insertAtTail(list, data);
        return;
    }
    
    Node *newNode = createNode(data);
    if (newNode == NULL) return;
    
    Node *current = list->tail->next;
    for (int i = 0; i < position - 1; i++) {
        current = current->next;
    }
    
    newNode->next = current->next;
    current->next = newNode;
    
    list->size++;
    printf("Pozisyon %d'e eklendi: %d\n", position, data);
}

void insertAfterValue(CircularLinkedList *list, int searchValue, int newData) {
    if (list->tail == NULL) {
        printf("Liste bos!\n");
        return;
    }
    
    Node *current = list->tail->next;
    do {
        if (current->data == searchValue) {
            Node *newNode = createNode(newData);
            if (newNode == NULL) return;
            
            newNode->next = current->next;
            current->next = newNode;
            
            if (current == list->tail) {
                list->tail = newNode;
            }
            
            list->size++;
            printf("%d'den sonra eklendi: %d\n", searchValue, newData);
            return;
        }
        current = current->next;
    } while (current != list->tail->next);
    
    printf("Deger bulunamadi: %d\n", searchValue);
}

int deleteFromHead(CircularLinkedList *list) {
    if (list->tail == NULL) {
        printf("Liste bos!\n");
        return -1;
    }
    
    Node *head = list->tail->next;
    int data = head->data;
    
    if (head == list->tail) {
        list->tail = NULL;
    } else {
        list->tail->next = head->next;
    }
    
    free(head);
    list->size--;
    printf("Bastan silindi: %d\n", data);
    return data;
}

int deleteFromTail(CircularLinkedList *list) {
    if (list->tail == NULL) {
        printf("Liste bos!\n");
        return -1;
    }
    
    int data = list->tail->data;
    
    if (list->tail->next == list->tail) {
        free(list->tail);
        list->tail = NULL;
    } else {
        Node *current = list->tail->next;
        while (current->next != list->tail) {
            current = current->next;
        }
        
        current->next = list->tail->next;
        free(list->tail);
        list->tail = current;
    }
    
    list->size--;
    printf("Sondan silindi: %d\n", data);
    return data;
}

int deleteAtPosition(CircularLinkedList *list, int position) {
    if (list->tail == NULL) {
        printf("Liste bos!\n");
        return -1;
    }
    
    if (position < 0 || position >= list->size) {
        printf("Gecersiz pozisyon!\n");
        return -1;
    }
    
    if (position == 0) {
        return deleteFromHead(list);
    }
    
    if (position == list->size - 1) {
        return deleteFromTail(list);
    }
    
    Node *current = list->tail->next;
    for (int i = 0; i < position - 1; i++) {
        current = current->next;
    }
    
    Node *toDelete = current->next;
    int data = toDelete->data;
    current->next = toDelete->next;
    
    free(toDelete);
    list->size--;
    printf("Pozisyon %d'den silindi: %d\n", position, data);
    return data;
}

int deleteByValue(CircularLinkedList *list, int value) {
    if (list->tail == NULL) {
        printf("Liste bos!\n");
        return -1;
    }
    
    Node *current = list->tail->next;
    int position = 0;
    
    do {
        if (current->data == value) {
            return deleteAtPosition(list, position);
        }
        current = current->next;
        position++;
    } while (current != list->tail->next);
    
    printf("Deger bulunamadi: %d\n", value);
    return -1;
}

void traverse(CircularLinkedList *list) {
    printf("Liste: ");
    if (list->tail == NULL) {
        printf("(bos)\n");
        return;
    }
    
    Node *current = list->tail->next;
    do {
        printf("[%d] -> ", current->data);
        current = current->next;
    } while (current != list->tail->next);
    
    printf("(HEAD'e dondu)\n");
}

void traverseNTimes(CircularLinkedList *list, int n) {
    if (list->tail == NULL) {
        printf("Liste bos!\n");
        return;
    }
    
    printf("%d kez gezinme: ", n);
    Node *current = list->tail->next;
    int count = 0;
    int printed = 0;
    
    while (count < n * list->size) {
        printf("%d ", current->data);
        current = current->next;
        count++;
        printed++;
        
        if (printed == list->size) {
            printf("| ");
            printed = 0;
        }
    }
    printf("\n");
}

Node* search(CircularLinkedList *list, int value) {
    if (list->tail == NULL) {
        printf("Liste bos!\n");
        return NULL;
    }
    
    Node *current = list->tail->next;
    int position = 0;
    
    do {
        if (current->data == value) {
            printf("Deger %d pozisyon %d'de bulundu.\n", value, position);
            return current;
        }
        current = current->next;
        position++;
    } while (current != list->tail->next);
    
    printf("Deger %d bulunamadi.\n", value);
    return NULL;
}

void printListInfo(CircularLinkedList *list) {
    printf("\n=== Liste Bilgisi ===\n");
    printf("Boyut: %d\n", list->size);
    if (list->tail) {
        printf("Head: %d\n", list->tail->next->data);
        printf("Tail: %d\n", list->tail->data);
    } else {
        printf("Liste bos\n");
    }
    traverse(list);
    printf("====================\n\n");
}

void clearList(CircularLinkedList *list) {
    while (list->tail != NULL) {
        deleteFromHead(list);
    }
    printf("Liste temizlendi.\n");
}

void splitList(CircularLinkedList *list, int position, 
               CircularLinkedList *list1, CircularLinkedList *list2) {
    if (list->tail == NULL || position <= 0 || position >= list->size) {
        printf("Gecersiz bolme pozisyonu!\n");
        return;
    }
    
    initList(list1);
    initList(list2);
    
    Node *head = list->tail->next;
    Node *current = head;
    
    for (int i = 0; i < position - 1; i++) {
        current = current->next;
    }
    
    list1->tail = current;
    list1->size = position;
    
    list2->tail = list->tail;
    list2->size = list->size - position;
    
    Node *list2Head = current->next;
    current->next = head;
    list->tail->next = list2Head;
    
    printf("Liste pozisyon %d'den bolundu.\n", position);
}

int josephus(int n, int k) {
    CircularLinkedList list;
    initList(&list);
    
    for (int i = 1; i <= n; i++) {
        insertAtTail(&list, i);
    }
    
    printf("\nJosephus Problemi: n=%d, k=%d\n", n, k);
    printf("Baslangic: ");
    traverse(&list);
    
    Node *current = list.tail->next;
    
    while (list.size > 1) {
        for (int i = 0; i < k - 1; i++) {
            current = current->next;
        }
        
        printf("Elenen: %d | ", current->data);
        
        Node *nextNode = current->next;
        deleteByValue(&list, current->data);
        current = nextNode;
        
        if (list.tail == NULL) break;
        if (current == list.tail->next) {
        }
    }
    
    int survivor = list.tail->data;
    printf("\nHayatta kalan: %d\n", survivor);
    
    clearList(&list);
    return survivor;
}

int main() {
    CircularLinkedList list;
    initList(&list);
    
    printf("=== CIRCULAR LINKED LIST ===\n\n");
    
    printf("--- EKLEME ISLEMLERI ---\n");
    insertAtTail(&list, 10);
    insertAtTail(&list, 20);
    insertAtTail(&list, 30);
    insertAtHead(&list, 5);
    insertAtPosition(&list, 15, 2);
    insertAfterValue(&list, 20, 25);
    
    printListInfo(&list);
    
    printf("--- DONGUSEL DAVRANIS ---\n");
    traverseNTimes(&list, 3);
    
    printf("\n--- ARAMA ---\n");
    search(&list, 15);
    search(&list, 100);
    
    printf("\n--- SILME ISLEMLERI ---\n");
    deleteFromHead(&list);
    printListInfo(&list);
    
    deleteFromTail(&list);
    printListInfo(&list);
    
    deleteByValue(&list, 15);
    printListInfo(&list);
    
    printf("--- JOSEPHUS PROBLEMI ---");
    josephus(7, 3);
    
    printf("\n--- TEMIZLEME ---\n");
    clearList(&list);
    printListInfo(&list);
    
    return 0;
}
