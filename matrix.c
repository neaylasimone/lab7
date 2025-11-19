#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// Assignment requires fixed 20x20 matrices
#define FIXED_SIZE 20

int MAX = FIXED_SIZE;

int matA[FIXED_SIZE][FIXED_SIZE];
int matB[FIXED_SIZE][FIXED_SIZE];

int matSumResult[FIXED_SIZE][FIXED_SIZE];
int matDiffResult[FIXED_SIZE][FIXED_SIZE];
int matProductResult[FIXED_SIZE][FIXED_SIZE];

// Exactly 10 threads required
#define NUM_THREADS 10

// Struct passed to each thread describing what rows it handles
typedef struct {
    int startRow;
    int endRow;
} ThreadData;

// Fill a matrix with random values 1–10
void fillMatrix(int matrix[FIXED_SIZE][FIXED_SIZE]) {
    for(int i = 0; i < MAX; i++) {
        for(int j = 0; j < MAX; j++) {
            matrix[i][j] = rand() % 10 + 1;
        }
    }
}

// Print a matrix
void printMatrix(int matrix[FIXED_SIZE][FIXED_SIZE]) {
    for(int i = 0; i < MAX; i++) {
        for(int j = 0; j < MAX; j++) {
            printf("%5d", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Thread: computes matrix sum on assigned row block
void* computeSum(void* args) {
    ThreadData* data = (ThreadData*) args;
    for(int i = data->startRow; i < data->endRow; i++) {
        for(int j = 0; j < MAX; j++) {
            matSumResult[i][j] = matA[i][j] + matB[i][j];
        }
    }
    return NULL;
}

// Thread: computes matrix difference on assigned row block
void* computeDiff(void* args) {
    ThreadData* data = (ThreadData*) args;
    for(int i = data->startRow; i < data->endRow; i++) {
        for(int j = 0; j < MAX; j++) {
            matDiffResult[i][j] = matA[i][j] - matB[i][j];
        }
    }
    return NULL;
}

// Thread: computes matrix multiplication on assigned row block
void* computeProduct(void* args) {
    ThreadData* data = (ThreadData*) args;
    for(int i = data->startRow; i < data->endRow; i++) {
        for(int j = 0; j < MAX; j++) {
            int sum = 0;
            for(int k = 0; k < MAX; k++) {
                sum += matA[i][k] * matB[k][j];
            }
            matProductResult[i][j] = sum;
        }
    }
    return NULL;
}

int main() {
    srand(time(0));

    // Always use 20x20 (as assignment requires)
    printf("Using fixed 20x20 matrices as required.\n\n");

    // 1. Fill the matrices with random values
    fillMatrix(matA);
    fillMatrix(matB);

    // 2. Print the initial matrices
    printf("Matrix A:\n");
    printMatrix(matA);

    printf("Matrix B:\n");
    printMatrix(matB);

    pthread_t threads[NUM_THREADS];
    ThreadData threadData[NUM_THREADS];

    // Each thread computes MAX/NUM_THREADS rows
    int rowsPerThread = MAX / NUM_THREADS;

    // ---- SUM (10 threads) ----
    for (int i = 0; i < NUM_THREADS; i++) {
        threadData[i].startRow = i * rowsPerThread;
        threadData[i].endRow = (i == NUM_THREADS - 1) ? MAX : (i + 1) * rowsPerThread;
        pthread_create(&threads[i], NULL, computeSum, &threadData[i]);
    }
    for (int i = 0; i < NUM_THREADS; i++) pthread_join(threads[i], NULL);

    // ---- DIFFERENCE (10 threads) ----
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, computeDiff, &threadData[i]);
    }
    for (int i = 0; i < NUM_THREADS; i++) pthread_join(threads[i], NULL);

    // ---- PRODUCT (10 threads) ----
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, computeProduct, &threadData[i]);
    }
    for (int i = 0; i < NUM_THREADS; i++) pthread_join(threads[i], NULL);

    // 6. Print the results
    printf("Results:\n");
    printf("Sum:\n");
    printMatrix(matSumResult);

    printf("Difference:\n");
    printMatrix(matDiffResult);

    printf("Product:\n");
    printMatrix(matProductResult);

    return 0;
}
