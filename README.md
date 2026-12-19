# Домашнее задание к работе 16

## Условие задачи
14. Массив $d_0, d_1, d_2, \ldots, d_h$, в котором разместить сначала все элементы массива $a_0, a_1, \ldots, a_n$, затем элементы массива $b_0, b_1, \ldots, b_m$ в обратном порядке и в конце накопленную сумму элементов массива $c_0, c_1, \ldots, c_l$.

## 1. Алгоритм и блок-схема

### Алгоритм
## Алгоритм домашнего задания (Вариант 14)

Программа формирует новый динамический массив `d` из трёх исходных массивов `a`, `b` и `c`. Домашнее задание реализовано в функции `dz()`.

### 1. Ввод данных и выделение памяти
Пользователь задаёт размеры массивов `n`, `m` и `l` (количество элементов). Размеры проверяются на принадлежность диапазону от 1 до 10 000. Функция `malloc()` выделяет память для исходных массивов и массива `d` размером `n + m + 1`. При неудачном выделении выводится сообщение об ошибке. Элементы исходных массивов вводятся с помощью функции `full_elements()`.

### 2. Формирование массива D
Переменная `k` определяет позицию следующей записи в результирующий массив. Первоначально `k = 0`.

* Первый цикл копирует все элементы массива `a` в обычном порядке.
* Второй цикл копирует массив `b` в обратном порядке, начиная с индекса `m - 1` и заканчивая индексом 0.
* Третий цикл последовательно суммирует элементы массива `c`. После завершения цикла накопленная сумма записывается последним элементом массива `d`.

### 3. Вывод и освобождение памяти
Функция `put_elements()` выводит сформированный массив. Независимо от результата выделения памяти и ввода функция `free()` освобождает все четыре динамических массива.

**Пример.** A = [1, 2], B = [3, 4, 5], C = [4, 5, 6]. D = [1, 2, 5, 4, 3, 15].

В задании 1 лабораторной части применено преобразование `arr[i] * 2` из работы 14. В задании 2.1 используется пункт 5: удаление двух максимальных элементов. Функция `find_max_index()` находит индекс максимума, а `delete_two_max()` дважды удаляет найденный элемент сдвигом остальных влево. В задании 2.2 используется пункт 5: вставка -999 перед максимальным элементом оставшегося массива. Функция `insert_before_max()` увеличивает размер массива посредством `realloc()` и сдвигает элементы вправо. Для последовательного выполнения обоих заданий исходный массив содержит не менее трёх элементов. В домашнем задании накопленная сумма понимается как одно итоговое значение.

### Блок-схема
![Блок-схема алгоритма](image.png)



## 2. Реализация программы(Лабораторная и домашняя)

```c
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
```

## 4. Информация о разработчике

Медведкин Артём Александрович группа бТИИ-262
