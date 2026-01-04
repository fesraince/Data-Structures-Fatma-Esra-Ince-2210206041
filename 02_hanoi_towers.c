#include <stdio.h>
#include <stdlib.h>

int moveCount = 0;

void hanoi(int n, char source, char auxiliary, char destination) {
    if (n == 1) {
        moveCount++;
        printf("Hareket %d: Disk 1, %c -> %c\n", moveCount, source, destination);
        return;
    }
    
    hanoi(n - 1, source, destination, auxiliary);
    
    moveCount++;
    printf("Hareket %d: Disk %d, %c -> %c\n", moveCount, n, source, destination);
    
    hanoi(n - 1, auxiliary, source, destination);
}

#define MAX_DISKS 10

typedef struct {
    int disks[MAX_DISKS];
    int top;
    char name;
} Tower;

Tower towers[3];

void initTowers(int n) {
    towers[0].name = 'A';
    towers[0].top = n - 1;
    for (int i = 0; i < n; i++) {
        towers[0].disks[i] = n - i;
    }
    
    towers[1].name = 'B';
    towers[1].top = -1;
    
    towers[2].name = 'C';
    towers[2].top = -1;
}

void printTowers(int n) {
    printf("\n");
    for (int level = n - 1; level >= 0; level--) {
        for (int t = 0; t < 3; t++) {
            printf("  ");
            if (level <= towers[t].top) {
                int diskSize = towers[t].disks[level];
                for (int s = n - diskSize; s > 0; s--) printf(" ");
                for (int s = 0; s < diskSize; s++) printf("=");
                printf("|");
                for (int s = 0; s < diskSize; s++) printf("=");
                for (int s = n - diskSize; s > 0; s--) printf(" ");
            } else {
                for (int s = 0; s < n; s++) printf(" ");
                printf("|");
                for (int s = 0; s < n; s++) printf(" ");
            }
            printf("  ");
        }
        printf("\n");
    }
    for (int t = 0; t < 3; t++) {
        printf("  ");
        for (int s = 0; s < 2 * n + 1; s++) printf("-");
        printf("  ");
    }
    printf("\n     A              B              C\n");
    printf("=====================================\n");
}

int getTowerIndex(char tower) {
    switch (tower) {
        case 'A': return 0;
        case 'B': return 1;
        case 'C': return 2;
    }
    return -1;
}

void moveDisk(char from, char to) {
    int fromIdx = getTowerIndex(from);
    int toIdx = getTowerIndex(to);
    
    int disk = towers[fromIdx].disks[towers[fromIdx].top];
    towers[fromIdx].top--;
    
    towers[toIdx].top++;
    towers[toIdx].disks[towers[toIdx].top] = disk;
}

void hanoiVisual(int n, char source, char auxiliary, char destination, int totalDisks) {
    if (n == 1) {
        moveCount++;
        printf("\nHareket %d: Disk 1, %c -> %c", moveCount, source, destination);
        moveDisk(source, destination);
        printTowers(totalDisks);
        return;
    }
    
    hanoiVisual(n - 1, source, destination, auxiliary, totalDisks);
    
    moveCount++;
    printf("\nHareket %d: Disk %d, %c -> %c", moveCount, n, source, destination);
    moveDisk(source, destination);
    printTowers(totalDisks);
    
    hanoiVisual(n - 1, auxiliary, source, destination, totalDisks);
}

void hanoiIterative(int n) {
    int totalMoves = (1 << n) - 1;
    char src = 'A', aux = 'B', dest = 'C';
    
    if (n % 2 == 0) {
        char temp = aux;
        aux = dest;
        dest = temp;
    }
    
    printf("\n=== ITERATIF COZUM ===\n");
    printf("Toplam hareket sayisi: %d\n\n", totalMoves);
    
    initTowers(n);
    printTowers(n);
    
    for (int i = 1; i <= totalMoves; i++) {
        if (i % 3 == 1) {
            int srcIdx = getTowerIndex(src);
            int destIdx = getTowerIndex(dest);
            
            if (towers[srcIdx].top == -1 || 
                (towers[destIdx].top != -1 && 
                 towers[destIdx].disks[towers[destIdx].top] < towers[srcIdx].disks[towers[srcIdx].top])) {
                printf("Hareket %d: %c -> %c\n", i, dest, src);
                moveDisk(dest, src);
            } else {
                printf("Hareket %d: %c -> %c\n", i, src, dest);
                moveDisk(src, dest);
            }
        } else if (i % 3 == 2) {
            int srcIdx = getTowerIndex(src);
            int auxIdx = getTowerIndex(aux);
            
            if (towers[srcIdx].top == -1 || 
                (towers[auxIdx].top != -1 && 
                 towers[auxIdx].disks[towers[auxIdx].top] < towers[srcIdx].disks[towers[srcIdx].top])) {
                printf("Hareket %d: %c -> %c\n", i, aux, src);
                moveDisk(aux, src);
            } else {
                printf("Hareket %d: %c -> %c\n", i, src, aux);
                moveDisk(src, aux);
            }
        } else {
            int auxIdx = getTowerIndex(aux);
            int destIdx = getTowerIndex(dest);
            
            if (towers[auxIdx].top == -1 || 
                (towers[destIdx].top != -1 && 
                 towers[destIdx].disks[towers[destIdx].top] < towers[auxIdx].disks[towers[auxIdx].top])) {
                printf("Hareket %d: %c -> %c\n", i, dest, aux);
                moveDisk(dest, aux);
            } else {
                printf("Hareket %d: %c -> %c\n", i, aux, dest);
                moveDisk(aux, dest);
            }
        }
    }
    
    printf("\nSon Durum:");
    printTowers(n);
}

int main() {
    int n;
    
    printf("=== HANOI KULELERI ===\n\n");
    printf("Disk sayisini girin (1-8): ");
    scanf("%d", &n);
    
    if (n < 1 || n > 8) {
        printf("Gecersiz disk sayisi!\n");
        return 1;
    }
    
    printf("\n=== REKURSIF COZUM ===\n");
    printf("Minimum hareket sayisi: %d\n\n", (1 << n) - 1);
    moveCount = 0;
    hanoi(n, 'A', 'B', 'C');
    
    if (n <= 4) {
        printf("\n=== GORSEL COZUM ===\n");
        moveCount = 0;
        initTowers(n);
        printf("Baslangic Durumu:");
        printTowers(n);
        hanoiVisual(n, 'A', 'B', 'C', n);
    }
    
    if (n <= 4) {
        moveCount = 0;
        hanoiIterative(n);
    }
    
    return 0;
}
