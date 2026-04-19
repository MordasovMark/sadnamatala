/*
    Assigned by:
    Student1_Full_Name #ID
    Student2_Full_Name #ID
*/

#define _CRT_SECURE_NO_WARNINGS

/* Libraries */

#include <stdio.h>
#include <malloc.h>

/* Constant definitions */

#define N 3
#define ROWS 4
#define COLS 5

/* Type definitions */

typedef struct number
{
    unsigned long long num;
    int sum;
} Number;

typedef struct triad
{
    int i, j, value;
} Triad;

typedef struct item
{
    Triad data;
    struct item* next;
} Item;

/* Function declarations */

void Ex1();
void Ex2();
void Ex3();

Number* squareSums(unsigned long long n1, unsigned long long n2, int* p_size);
int** matrixSumNeighbor(int A[][COLS], int rows, int cols);
int createSortedSparseList(int** A, int rows, int cols, Item** lst);

/* Declarations of auxiliary functions */

int isPerfectSquare(int num);
int digitSum(unsigned long long num);
int neighborSum(int A[][COLS], int rows, int cols, int i, int j);
int** allocMatrix(int rows, int cols);
Triad createThree(int i, int j, int value);
void insert(Item** lst, Triad data); // Added insert function declaration

void printArray(Number* arr, int size);
void inputMatrix(int A[][COLS], int rows, int cols);
void printMatrix(int A[][COLS], int rows, int cols);
void printDynamicMatrix(int** A, int rows, int cols);
void freeMatrix(int** A, int rows); 
void inputDynamicMatrix(int** A, int rows, int cols);
void printList(Item* lst);
void freeList(Item* lst);

/* ------------------------------- */

int main()
{
    int select = 0, i, all_Ex_in_loop = 0;
    printf("Run menu once or cyclically?\n(Once - enter 0, cyclically - enter other number) ");
    if (scanf("%d", &all_Ex_in_loop) == 1)
        do
        {
            for (i = 1; i <= N; i++)
                printf("Ex%d--->%d\n", i, i);
            printf("EXIT-->0\n");
            do {
                select = 0;
                printf("please select 0-%d : ", N);
                scanf("%d", &select);
            } while ((select < 0) || (select > N));
            switch (select)
            {
            case 1: Ex1(); break;
            case 2: Ex2(); break;
            case 3: Ex3(); break;
            }
        } while (all_Ex_in_loop && select);
    return 0;
}


/* Function definitions */

void Ex1()
{
    unsigned long long n1, n2, temp;
    int size = 0;

    printf("Enter two positive integers (n1 and n2): ");
    scanf("%llu %llu", &n1, &n2);

    if (n1 > n2) {
        temp = n1;
        n1 = n2;
        n2 = temp;
    }

    Number* resultArr = squareSums(n1, n2, &size);
    printArray(resultArr, size);

    if (resultArr != NULL) {
        free(resultArr);
    }
}

void Ex2()
{
    int A[ROWS][COLS];
    int rows = ROWS;
    int cols = COLS;

    // Init static matrix
    inputMatrix(A, rows, cols);

    // Print original matrix
    printf("Original Matrix A:\n");
    printMatrix(A, rows, cols);

    // Calculate neighbors sum into dynamic matrix B
    int** B = matrixSumNeighbor(A, rows, cols);

    // Print dynamic matrix B
    printf("\nNeighbors Sum Matrix B:\n");
    printDynamicMatrix(B, rows, cols);

    // Free memory
    freeMatrix(B, rows);
}

void Ex3()
{
    int rows, cols;
    printf("Enter number of rows and columns for sparse matrix: ");
    scanf("%d %d", &rows, &cols);

    // Allocate and input matrix
    int** A = allocMatrix(rows, cols);
    inputDynamicMatrix(A, rows, cols);

    // Print the matrix
    printf("\nOriginal Matrix:\n");
    printDynamicMatrix(A, rows, cols);

    // Create sorted list
    Item* sparseList = NULL;
    int count = createSortedSparseList(A, rows, cols, &sparseList);

    // Print results
    printf("\nTotal non-zero elements: %d\n", count);
    printList(sparseList);

    // Free all allocated memory
    freeMatrix(A, rows);
    freeList(sparseList);
}

Number* squareSums(unsigned long long n1, unsigned long long n2, int* p_size)
{
    int dyn_size = 1;
    int count = 0;
    Number* arr = (Number*)calloc(dyn_size, sizeof(Number));
    int tempNum = 0;

    // Using unsigned long long to prevent overflow
    for (unsigned long long i = n1; i <= n2; i++) {
        tempNum = digitSum(i);
        if (isPerfectSquare(tempNum) == 1) {
            if (count == dyn_size) {
                dyn_size *= 2;
                Number* temp = (Number*)realloc(arr, dyn_size * sizeof(Number));
                if (temp != NULL) {
                    arr = temp;
                }
            }
            arr[count].num = i;
            arr[count].sum = tempNum;
            count++;
        }
    }

    if (count == 0) {
        free(arr);
        *p_size = 0;
        return NULL;
    }

    Number* exact_arr = (Number*)realloc(arr, count * sizeof(Number));
    if (exact_arr != NULL) {
        arr = exact_arr;
    }

    *p_size = count;
    return arr;
}

int** matrixSumNeighbor(int A[][COLS], int rows, int cols)
{
    int** matrix = allocMatrix(rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = neighborSum(A, rows, cols, i, j);
        }
    }
    return matrix;
}

int createSortedSparseList(int** A, int rows, int cols, Item** lst)
{
    int count = 0;
    *lst = NULL; // Ensure list starts empty

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (A[i][j] != 0) {
                Triad newTriad = createThree(i, j, A[i][j]);
                insert(lst, newTriad);
                count++;
            }
        }
    }
    return count;
}


/* Definitions of auxiliary functions */

int isPerfectSquare(int num) {
    if (num < 0) return 0;
    if (num == 1 || num == 0) {
        return 1;
    }
    for (int i = 1; i <= num / 2; i++) {
        if (i * i == num) {
            return 1;
        }
    }
    return 0;
}

int digitSum(unsigned long long num) {
    int sum = 0;
    while (num != 0) {
        sum += num % 10;
        num /= 10;
    }
    return sum;
}

int neighborSum(int A[][COLS], int rows, int cols, int i, int j) {
    int sum = 0;
    if (i != 0) { // UPPER neighbor
        sum += A[i - 1][j];
    }
    if (i != rows - 1) { // LOWER neighbor
        sum += A[i + 1][j];
    }
    if (j != cols - 1) { // RIGHT neighbor
        sum += A[i][j + 1];
    }
    if (j != 0) { // LEFT neighbor
        sum += A[i][j - 1];
    }
    return sum;
}

int** allocMatrix(int rows, int cols) {
    int** matrix = (int**)calloc(rows, sizeof(int*));
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int*)malloc(cols * sizeof(int));
    }
    return matrix;
}

Triad createThree(int i, int j, int value) {
    Triad t;
    t.i = i;
    t.j = j;
    t.value = value;
    return t;
}

void insert(Item** lst, Triad data) {
    Item* newItem = (Item*)malloc(sizeof(Item));
    newItem->data = data;
    newItem->next = NULL;

    // If list is empty or new item is smaller than head
    if (*lst == NULL || (*lst)->data.value > data.value) {
        newItem->next = *lst;
        *lst = newItem;
        return;
    }

    // Find the right position to insert
    Item* current = *lst;
    while (current->next != NULL && current->next->data.value <= data.value) {
        current = current->next;
    }

    newItem->next = current->next;
    current->next = newItem;
}

void printArray(Number* arr, int size) {
    if (arr == NULL || size <= 0) {
        printf("[]\n");
        return;
    }

    printf("+-------+");
    for (int i = 0; i < size; i++) {
        printf("-------+");
    }
    printf("\n");

    printf("|  Num  |");
    for (int i = 0; i < size; i++) {
        printf(" %-5llu |", arr[i].num);
    }
    printf("\n");

    printf("+-------+");
    for (int i = 0; i < size; i++) {
        printf("-------+");
    }
    printf("\n");

    printf("|  Sum  |");
    for (int i = 0; i < size; i++) {
        printf(" %-5d |", arr[i].sum);
    }
    printf("\n");

    printf("+-------+");
    for (int i = 0; i < size; i++) {
        printf("-------+");
    }
    printf("\n");
}

void inputMatrix(int A[][COLS], int rows, int cols) {
    int val = 1;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            A[i][j] = val++;
        }
    }
}

void printMatrix(int A[][COLS], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%4d", A[i][j]);
        }
        printf("\n");
    }
}

void printDynamicMatrix(int** A, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%4d", A[i][j]);
        }
        printf("\n");
    }
}

void inputDynamicMatrix(int** A, int rows, int cols) {
    printf("Please enter %d numbers for the matrix:\n", rows * cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &A[i][j]);
        }
    }
}

void freeMatrix(int** A, int rows) {
    for (int i = 0; i < rows; i++) {
        free(A[i]);
    }
    free(A);
}

void printList(Item* lst) {
    printf("List:\n");
    Item* current = lst;
    while (current != NULL) {
        printf("%d, %d, %d\n", current->data.value, current->data.i, current->data.j);
        current = current->next;
    }
}

void freeList(Item* lst) {
    Item* current = lst;
    Item* nextItem;
    while (current != NULL) {
        nextItem = current->next;
        free(current);
        current = nextItem;
    }
}