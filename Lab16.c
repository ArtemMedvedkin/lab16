#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

#define MAX 10000

double* full_elements(double* arr, int size);
double* calc_elements(double* arr, int size);
int put_elements(const double* arr, int size);
int find_max_index(const double* arr, int size);
int delete_two_max(double* arr, int size);
double* insert_before_max(double* arr, int* size);
void zd1(void);
void zd2(void);
void dz(void);

int main(void) {
    setlocale(LC_CTYPE, "");
    srand((unsigned)time(NULL));
    int choice;
    puts("1 - Задание 1, 2 - Задание 2, 3 - Домашнее задание, 0 - Выход");
    while (printf("Выбор: "), scanf("%d", &choice) == 1 && choice != 0) {
        switch (choice) {
            case 1: zd1(); break;
            case 2: zd2(); break;
            case 3: dz(); break;
            default: puts("Неверный номер");
        }
    }
    return 0;
}

double* full_elements(double* arr, int size) {
    for (int i = 0; i < size; i++)
        if (scanf("%lf", &arr[i]) != 1)
            return NULL;
    return arr;
}

double* calc_elements(double* arr, int size) {
    double* result = malloc(size * sizeof(double));
    if (result == NULL)
        return NULL;
    for (int i = 0; i < size; i++)
        result[i] = arr[i] * 2;
    return result;
}

int put_elements(const double* arr, int size) {
    for (int i = 0; i < size; i++)
        printf("%.2f ", arr[i]);
    puts("");
    return 0;
}

void zd1(void) {
    int size;
    printf("Размер массива: ");
    if (scanf("%d", &size) != 1 || size < 1 || size > MAX)
        return;
    double* arr = malloc(size * sizeof(double));
    if (arr == NULL) {
        puts("Ошибка выделения памяти");
        return;
    }
    puts("Введите элементы:");
    if (full_elements(arr, size) == NULL) {
        free(arr);
        return;
    }
    double* result = calc_elements(arr, size);
    if (result == NULL) {
        puts("Ошибка выделения памяти");
        free(arr);
        return;
    }
    puts("Исходный массив:");
    put_elements(arr, size);
    puts("Обработанный массив:");
    put_elements(result, size);
    free(result);
    free(arr);
}

int find_max_index(const double* arr, int size) {
    int index = 0;
    for (int i = 1; i < size; i++)
        if (arr[i] > arr[index])
            index = i;
    return index;
}

int delete_two_max(double* arr, int size) {
    for (int k = 0; k < 2 && size > 0; k++) {
        int index = find_max_index(arr, size);
        for (int i = index; i < size - 1; i++)
            arr[i] = arr[i + 1];
        size--;
    }
    return size;
}

double* insert_before_max(double* arr, int* size) {
    if (*size == 0)
        return arr;

    int index = find_max_index(arr, *size);
    double* temp = realloc(arr, (*size + 1) * sizeof(double));
    if (temp == NULL)
        return NULL;

    for (int i = *size; i > index; i--)
        temp[i] = temp[i - 1];

    temp[index] = -999;
    (*size)++;
    return temp;
}

void zd2(void) {
    int size;
    printf("Размер массива (от 3): ");
    if (scanf("%d", &size) != 1 || size < 3 || size > MAX) {
        puts("Неверный размер");
        return;
    }

    double* arr = malloc(size * sizeof(double));
    if (arr == NULL) {
        puts("Ошибка выделения памяти");
        return;
    }

    for (int i = 0; i < size; i++)
        arr[i] = 2.0 * rand() / RAND_MAX - 1.0;

    puts("Исходный массив:");
    put_elements(arr, size);

    size = delete_two_max(arr, size);
    puts("После удаления двух максимальных элементов:");
    put_elements(arr, size);

    double* temp = insert_before_max(arr, &size);
    if (temp != NULL) {
        arr = temp;
        puts("После вставки -999 перед максимальным:");
        put_elements(arr, size);
    } else {
        puts("Ошибка изменения размера массива");
    }

    free(arr);
}

void dz(void) {
    int n, m, l;
    printf("Введите размеры массивов A, B, C: ");
    if (scanf("%d%d%d", &n, &m, &l) != 3 ||
        n < 1 || n > MAX || m < 1 || m > MAX || l < 1 || l > MAX) {
        puts("Неверный размер");
        return;
    }
    double* a = malloc(n * sizeof(double));
    double* b = malloc(m * sizeof(double));
    double* c = malloc(l * sizeof(double));
    double* d = malloc((n + m + 1) * sizeof(double));
    if (a == NULL || b == NULL || c == NULL || d == NULL) {
        puts("Ошибка выделения памяти");
    } else {
        puts("Введите A, затем B и C:");
        if (full_elements(a, n) && full_elements(b, m) && full_elements(c, l)) {
            int k = 0;
            for (int i = 0; i < n; i++)
                d[k++] = a[i];
            for (int i = m - 1; i >= 0; i--)
                d[k++] = b[i];
            double sum = 0;
            for (int i = 0; i < l; i++)
                sum += c[i];
            d[k++] = sum;
            puts("Массив D:");
            put_elements(d, k);
        } else {
            puts("Ошибка ввода");
        }
    }
    free(a);
    free(b);
    free(c);
    free(d);
}
