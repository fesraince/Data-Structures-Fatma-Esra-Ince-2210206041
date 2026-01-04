#include <stdio.h>
#include <stdlib.h>

#define MAX_TERMS 100

typedef struct {
    int row;
    int col;
    int value;
} SparseElement;

typedef struct {
    int rows;
    int cols;
    int numTerms;
    SparseElement terms[MAX_TERMS];
} SparseMatrix;

SparseMatrix convertToSparse(int matrix[][10], int rows, int cols) {
    SparseMatrix sparse;
    sparse.rows = rows;
    sparse.cols = cols;
    sparse.numTerms = 0;
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (matrix[i][j] != 0) {
                sparse.terms[sparse.numTerms].row = i;
                sparse.terms[sparse.numTerms].col = j;
                sparse.terms[sparse.numTerms].value = matrix[i][j];
                sparse.numTerms++;
            }
        }
    }
    return sparse;
}

void convertToNormal(SparseMatrix sparse, int matrix[][10]) {
    for (int i = 0; i < sparse.rows; i++) {
        for (int j = 0; j < sparse.cols; j++) {
            matrix[i][j] = 0;
        }
    }
    
    for (int i = 0; i < sparse.numTerms; i++) {
        matrix[sparse.terms[i].row][sparse.terms[i].col] = sparse.terms[i].value;
    }
}

void printSparseMatrix(SparseMatrix sparse) {
    printf("\nSparse Matris Gosterimi:\n");
    printf("Satirlar: %d, Sutunlar: %d, Sifir Olmayan Elemanlar: %d\n", 
           sparse.rows, sparse.cols, sparse.numTerms);
    printf("\nSatir\tSutun\tDeger\n");
    printf("------------------------\n");
    for (int i = 0; i < sparse.numTerms; i++) {
        printf("%d\t%d\t%d\n", 
               sparse.terms[i].row, 
               sparse.terms[i].col, 
               sparse.terms[i].value);
    }
}

void printMatrix(int matrix[][10], int rows, int cols) {
    printf("\nNormal Matris:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%4d ", matrix[i][j]);
        }
        printf("\n");
    }
}

SparseMatrix transposeSparse(SparseMatrix sparse) {
    SparseMatrix result;
    result.rows = sparse.cols;
    result.cols = sparse.rows;
    result.numTerms = sparse.numTerms;
    
    if (sparse.numTerms > 0) {
        int currentPos = 0;
        for (int col = 0; col < sparse.cols; col++) {
            for (int i = 0; i < sparse.numTerms; i++) {
                if (sparse.terms[i].col == col) {
                    result.terms[currentPos].row = sparse.terms[i].col;
                    result.terms[currentPos].col = sparse.terms[i].row;
                    result.terms[currentPos].value = sparse.terms[i].value;
                    currentPos++;
                }
            }
        }
    }
    return result;
}

int main() {
    int matrix[10][10] = {
        {0, 0, 3, 0, 4},
        {0, 0, 5, 7, 0},
        {0, 0, 0, 0, 0},
        {0, 2, 6, 0, 0},
        {0, 0, 0, 0, 0}
    };
    
    int rows = 5, cols = 5;
    
    printf("=== SPARSE MATRIX DONUSUMU ===\n");
    
    printMatrix(matrix, rows, cols);
    
    SparseMatrix sparse = convertToSparse(matrix, rows, cols);
    printSparseMatrix(sparse);
    
    int normalMemory = rows * cols * sizeof(int);
    int sparseMemory = sizeof(SparseMatrix);
    printf("\nBellek Kullanimi:\n");
    printf("Normal matris: %d byte\n", normalMemory);
    printf("Sparse matris: %d byte\n", sparseMemory);
    printf("Tasarruf: %d byte\n", normalMemory - sparseMemory);
    
    printf("\n=== TRANSPOSE ISLEMI ===");
    SparseMatrix transposed = transposeSparse(sparse);
    printSparseMatrix(transposed);
    
    int resultMatrix[10][10];
    convertToNormal(transposed, resultMatrix);
    printf("\nTranspose Sonucu (Normal Matris):");
    printMatrix(resultMatrix, transposed.rows, transposed.cols);
    
    return 0;
}
