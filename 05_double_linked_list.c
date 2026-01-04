#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    int size;
} DoublyLinkedList;

Node* createNode(int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Bellek hatasi!\n");
        return NULL;
    }
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void initList(DoublyLinkedList *list) {
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

void insertAtHead(DoublyLinkedList *list, int data) {
    Node *newNode = createNode(data);
    if (newNode == NULL) return;
    
    if (list->head == NULL) {
        list->head = newNode;
        list->tail = newNode;
    } else {
        newNode->next = list->head;
        list->head->prev = newNode;
        list->head = newNode;
    }
    list->size++;
    printf("Basa eklendi: %d\n", data);
}

void insertAtTail(DoublyLinkedList *list, int data) {
    Node *newNode = createNode(data);
    if (newNode == NULL) return;
    
    if (list->tail == NULL) {
        list->head = newNode;
        list->tail = newNode;
    } else {
        newNode->prev = list->tail;
        list->tail->next = newNode;
        list->tail = newNode;
    }
    list->size++;
    printf("Sona eklendi: %d\n", data);
}

void insertAtPosition(DoublyLinkedList *list, int data, int position) {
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
    
    Node *current = list->head;
    for (int i = 0; i < position; i++) {
        current = current->next;
    }
    
    newNode->prev = current->prev;
    newNode->next = current;
    current->prev->next = newNode;
    current->prev = newNode;
    
    list->size++;
    printf("Pozisyon %d'e eklendi: %d\n", position, data);
}

void insertAfterValue(DoublyLinkedList *list, int searchValue, int newData) {
    Node *current = list->head;
    
    while (current != NULL) {
        if (current->data == searchValue) {
            Node *newNode = createNode(newData);
            if (newNode == NULL) return;
            
            newNode->prev = current;
            newNode->next = current->next;
            
            if (current->next != NULL) {
                current->next->prev = newNode;
            } else {
                list->tail = newNode;
            }
            current->next = newNode;
            
            list->size++;
            printf("%d'den sonra eklendi: %d\n", searchValue, newData);
            return;
        }
        current = current->next;
    }
    printf("Deger bulunamadi: %d\n", searchValue);
}

int deleteFromHead(DoublyLinkedList *list) {
    if (list->head == NULL) {
        printf("Liste bos!\n");
        return -1;
    }
    
    Node *temp = list->head;
    int data = temp->data;
    
    if (list->head == list->tail) {
        list->head = NULL;
        list->tail = NULL;
    } else {
        list->head = list->head->next;
        list->head->prev = NULL;
    }
    
    free(temp);
    list->size--;
    printf("Bastan silindi: %d\n", data);
    return data;
}

int deleteFromTail(DoublyLinkedList *list) {
    if (list->tail == NULL) {
        printf("Liste bos!\n");
        return -1;
    }
    
    Node *temp = list->tail;
    int data = temp->data;
    
    if (list->head == list->tail) {
        list->head = NULL;
        list->tail = NULL;
    } else {
        list->tail = list->tail->prev;
        list->tail->next = NULL;
    }
    
    free(temp);
    list->size--;
    printf("Sondan silindi: %d\n", data);
    return data;
}

int deleteAtPosition(DoublyLinkedList *list, int position) {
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
    
    Node *current = list->head;
    for (int i = 0; i < position; i++) {
        current = current->next;
    }
    
    int data = current->data;
    current->prev->next = current->next;
    current->next->prev = current->prev;
    
    free(current);
    list->size--;
    printf("Pozisyon %d'den silindi: %d\n", position, data);
    return data;
}

int deleteByValue(DoublyLinkedList *list, int value) {
    Node *current = list->head;
    int position = 0;
    
    while (current != NULL) {
        if (current->data == value) {
            return deleteAtPosition(list, position);
        }
        current = current->next;
        position++;
    }
    
    printf("Deger bulunamadi: %d\n", value);
    return -1;
}

void traverseForward(DoublyLinkedList *list) {
    printf("Ileri Gezinme: ");
    if (list->head == NULL) {
        printf("Liste bos!\n");
        return;
    }
    
    Node *current = list->head;
    printf("NULL <-> ");
    while (current != NULL) {
        printf("[%d] <-> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

void traverseBackward(DoublyLinkedList *list) {
    printf("Geri Gezinme:  ");
    if (list->tail == NULL) {
        printf("Liste bos!\n");
        return;
    }
    
    Node *current = list->tail;
    printf("NULL <-> ");
    while (current != NULL) {
        printf("[%d] <-> ", current->data);
        current = current->prev;
    }
    printf("NULL\n");
}

Node* search(DoublyLinkedList *list, int value) {
    Node *current = list->head;
    int position = 0;
    
    while (current != NULL) {
        if (current->data == value) {
            printf("Deger %d pozisyon %d'de bulundu.\n", value, position);
            return current;
        }
        current = current->next;
        position++;
    }
    
    printf("Deger %d bulunamadi.\n", value);
    return NULL;
}

int getSize(DoublyLinkedList *list) {
    return list->size;
}

int isEmpty(DoublyLinkedList *list) {
    return list->head == NULL;
}

void clearList(DoublyLinkedList *list) {
    while (list->head != NULL) {
        deleteFromHead(list);
    }
    printf("Liste temizlendi.\n");
}

void reverseList(DoublyLinkedList *list) {
    if (list->head == NULL || list->head == list->tail) {
        return;
    }
    
    Node *current = list->head;
    Node *temp = NULL;
    
    while (current != NULL) {
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        current = current->prev;
    }
    
    temp = list->head;
    list->head = list->tail;
    list->tail = temp;
    
    printf("Liste ters cevirildi.\n");
}

void printListInfo(DoublyLinkedList *list) {
    printf("\n=== Liste Bilgisi ===\n");
    printf("Boyut: %d\n", list->size);
    printf("Head: %s\n", list->head ? "var" : "NULL");
    printf("Tail: %s\n", list->tail ? "var" : "NULL");
    if (list->head) printf("Ilk eleman: %d\n", list->head->data);
    if (list->tail) printf("Son eleman: %d\n", list->tail->data);
    traverseForward(list);
    traverseBackward(list);
    printf("====================\n\n");
}

int main() {
    DoublyLinkedList list;
    initList(&list);
    
    printf("=== DOUBLE LINKED LIST ===\n\n");
    
    printf("--- EKLEME ISLEMLERI ---\n");
    insertAtTail(&list, 10);
    insertAtTail(&list, 20);
    insertAtTail(&list, 30);
    insertAtHead(&list, 5);
    insertAtPosition(&list, 15, 2);
    insertAfterValue(&list, 20, 25);
    
    printListInfo(&list);
    
    printf("--- ARAMA ---\n");
    search(&list, 15);
    search(&list, 100);
    
    printf("\n--- SILME ISLEMLERI ---\n");
    deleteFromHead(&list);
    printListInfo(&list);
    
    deleteFromTail(&list);
    printListInfo(&list);
    
    deleteByValue(&list, 15);
    printListInfo(&list);
    
    deleteAtPosition(&list, 1);
    printListInfo(&list);
    
    printf("--- TERS CEVIRME ---\n");
    insertAtTail(&list, 40);
    insertAtTail(&list, 50);
    printListInfo(&list);
    
    reverseList(&list);
    printListInfo(&list);
    
    printf("--- TEMIZLEME ---\n");
    clearList(&list);
    printListInfo(&list);
    
    return 0;
}
