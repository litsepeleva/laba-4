#include <stdio.h>
#include <stdlib.h>
#include <time.h>
void pus(int array[], int n) {
    int i, j, temp;
    for (i=0; i < n-1; i++)
        for (j=0; j< n-i-1; j++)
            if (array[j] > array[j+1]) {
                temp = array[j]; array[j] = array[j+1]; array[j+1] = temp;
            }
}
void vb(int array[], int n) {
    int i, j, min_idx, temp;
    for (i=0; i < n-1; i++) {
        min_idx = i;
        for (j = i+1; j<n; j++)
            if (array[j] < array[min_idx])
                min_idx = j;
        temp = array[min_idx]; array[min_idx] = array[i]; array[i] = temp;
    }
}
void quick(int array[], int low, int high) {
    if (low < high) {
        int pivot = array[high];
        int i = low - 1, j, temp;
        for (j = low; j < high; j++) {
            if (array[j] < pivot) {
                i++;
                temp = array[i]; array[i] = array[j]; array[j] = temp;
            }
        }
        temp = array[i+1]; array[i+1] = array[high]; array[high] = temp;
        int pi = i+1;
        quick(array, low, pi - 1);
        quick(array, pi + 1, high);
    }
}
void copyArray(int* src, int* dst, int n) {
    for (int i=0; i<n; i++)
        dst[i] = src[i];
}
void printtable(double pust, double vbt, double quickt) {
    printf("| %-20s | %-16s  |\n", "сортировка", "время");
    printf("..................................\n");
    printf("| %-20s | %16.6f |\n", "пузырьковая", pust);
    printf("| %-20s | %16.6f |\n", "выбором", vbt);
    printf("| %-20s | %16.6f |\n", "быстрая", quickt);
}
int main() {
    int n;
    printf("Введите размер массива: ");
    scanf("%d", &n);
    int* original = (int*)malloc(n * sizeof(int));
    int* array = (int*)malloc(n * sizeof(int));
    if (!original || !array) {
        printf("Ошибка выделения памяти\n");
        return 1;
    }
    srand(time(NULL));
    for (int i=0; i<n; i++)
        original[i] = rand() % 100000;
    clock_t start, end;
    double pustime, vbtime, quicktime;

    copyArray(original, array, n);
    start = clock();
    pus(array, n);
    end = clock();
    pustime = ((double)(end-start)) / CLOCKS_PER_SEC;
    
    copyArray(original, array, n);
    start = clock();
    vb(array, n);
    end = clock();
    vbtime = ((double)(end-start)) / CLOCKS_PER_SEC;
    
    copyArray(original, array, n);
    start = clock();
    quick(array, 0, n-1);
    end = clock();
    quicktime = ((double)(end - start)) / CLOCKS_PER_SEC;
    
    printtable(pustime, vbtime, quicktime);
    free(original);
    free(array);
    return 0;
}
