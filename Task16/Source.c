#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// ==========================================
// ФУНКЦИИ ИЗ ЛАБОРАТОРНОЙ РАБОТЫ №14
// ==========================================

// Заполнение массива значениями функции (например, f(x) = x^2 - 2x)
double* full_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        double x = i * 0.5; // шаг аргумента
        ptr_array[i] = x * x - 2 * x;
    }
    return ptr_array;
}

// Заполнение массива случайными вещественными числами в диапазоне [min, max]
double* full_random(double* ptr_array, int size, double min, double max) {
    for (int i = 0; i < size; i++) {
        ptr_array[i] = min + (double)rand() / RAND_MAX * (max - min);
    }
    return ptr_array;
}

// Преобразование элементов массива (пример из Лаб. 11: возведение в квадрат)
double* calc_elements(double* ptr_array, int size) {
    double* new_arr = (double*)malloc(size * sizeof(double));
    if (new_arr == NULL) return NULL;

    for (int i = 0; i < size; i++) {
        new_arr[i] = ptr_array[i] * ptr_array[i]; // замените на формулу из вашего варианта Лаб. 11
    }
    return new_arr;
}

// Печать элементов массива
int put_elements(double* ptr_array, int size) {
    if (ptr_array == NULL || size <= 0) {
        printf("Массив пуст.\n");
        return -1;
    }
    for (int i = 0; i < size; i++) {
        printf("%.2f ", ptr_array[i]);
    }
    printf("\n");
    return 0;
}

// ==========================================
// ФУНКЦИИ ЗАДАНИЯ 2 (УДАЛЕНИЕ И ВСТАВКА)
// ==========================================

// 2.1 Удаление элемента по индексу k (из методички)
int delete_k(double* ptr_arr, int size, int k) {
    if (k < 0 || k >= size) return size;
    int n = size - 1;
    for (int i = k; i < (size - 1); i++) {
        ptr_arr[i] = ptr_arr[i + 1];
    }
    return n; // возвращает новое число элементов массива
}

// 2.2 Вставка значения num по индексу index (адаптировано под double по 2-му фото)
double* insert(double* ptr_arr, int* size, int index, double num) {
    if (ptr_arr == NULL || index < 0 || index > *size) return ptr_arr;

    int size_n = (*size) + 1;
    double* ptr_arr_n = (double*)realloc(ptr_arr, size_n * sizeof(double));
    if (ptr_arr_n == NULL) return ptr_arr; // если память не выделилась, возвращаем старый указатель

    ptr_arr = ptr_arr_n;
    for (int i = size_n - 1; i > index; i--) {
        ptr_arr[i] = ptr_arr[i - 1];
    }
    ptr_arr[index] = num;
    *size = size_n;
    return ptr_arr;
}

// ==========================================
// ФУНКЦИЯ ДОМАШНЕГО ЗАДАНИЯ (ВАРИАНТ 16, ФОТО 4)
// ==========================================
/* Условие: Сформировать массив d0..dh, в котором большее из a_i и b_i принять
   в качестве четного элемента, а меньшее из c_i и b_i - в качестве нечетного. */
double* build_array_d(double* a, int n, double* b, int m, double* c, int l, int* size_d) {
    // Находим минимальную длину из трех массивов, чтобы не выйти за границы памяти
    int min_len = n;
    if (m < min_len) min_len = m;
    if (l < min_len) min_len = l;

    // Для каждой пары индексов i формируются 2 элемента: четный (2*i) и нечетный (2*i + 1)
    *size_d = min_len * 2;
    double* d = (double*)malloc((*size_d) * sizeof(double));
    if (d == NULL) return NULL;

    for (int i = 0; i < min_len; i++) {
        // Четный индекс массива d: max(a[i], b[i])
        d[2 * i] = (a[i] > b[i]) ? a[i] : b[i];
        // Нечетный индекс массива d: min(c[i], b[i])
        d[2 * i + 1] = (c[i] < b[i]) ? c[i] : b[i];
    }
    return d;
}

// ==========================================
// ГЛАВНАЯ ФУНКЦИЯ
// ==========================================
int main() {
    srand((unsigned int)time(NULL));

    // --- ЗАДАНИЕ 1 ---
    printf("=== ЗАДАНИЕ 1 ===\n");
    double* ptr_array;
    int size;

    printf("Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        puts("Ошибка ввода размера");
        return -1;
    }

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    full_elements(ptr_array, size);
    printf("Исходный массив: ");
    put_elements(ptr_array, size);

    double* calc_arr = calc_elements(ptr_array, size);
    printf("Преобразованный массив: ");
    put_elements(calc_arr, size);

    free(ptr_array);
    free(calc_arr);

    // --- ЗАДАНИЕ 2 ---
    printf("\n=== ЗАДАНИЕ 2 ===\n");
    int size2 = 10;
    double* arr2 = (double*)malloc(size2 * sizeof(double));
    if (arr2 == NULL) return -1;

    full_random(arr2, size2, -1.0, 1.0);
    printf("Массив случайных чисел [-1; 1]:\n");
    put_elements(arr2, size2);

    // 2.1 Удаление элемента (пример: пункт 1 - удаление элемента с заданным номером k = 2)
    int k = 2;
    size2 = delete_k(arr2, size2, k);
    arr2 = (double*)realloc(arr2, size2 * sizeof(double)); // ужимаем память
    printf("После удаления элемента с индексом %d:\n", k);
    put_elements(arr2, size2);

    // 2.2 Вставка -999 (пример: пункт 1 - вставка в случайную позицию)
    int rand_pos = rand() % (size2 + 1);
    arr2 = insert(arr2, &size2, rand_pos, -999.0);
    printf("После вставки -999 на позицию %d:\n", rand_pos);
    put_elements(arr2, size2);

    free(arr2);

    // --- ДОМАШНЕЕ ЗАДАНИЕ (ВАРИАНТ 16) ---
    printf("\n=== ДОМАШНЕЕ ЗАДАНИЕ (ВАРИАНТ 16) ===\n");
    // Размеры массивов случайно от 10 до 50 (по условию на 3-м фото)
    int n = 10 + rand() % 41;
    int m = 10 + rand() % 41;
    int l = 10 + rand() % 41;

    double* a = (double*)malloc(n * sizeof(double));
    double* b = (double*)malloc(m * sizeof(double));
    double* c = (double*)malloc(l * sizeof(double));

    full_random(a, n, -10.0, 10.0);
    full_random(b, m, -10.0, 10.0);
    full_random(c, l, -10.0, 10.0);

    printf("Массив A (%d эл.): ", n); put_elements(a, n);
    printf("Массив B (%d эл.): ", m); put_elements(b, m);
    printf("Массив C (%d эл.): ", l); put_elements(c, l);

    int size_d = 0;
    double* d = build_array_d(a, n, b, m, c, l, &size_d);

    printf("Результирующий массив D (%d эл.): ", size_d);
    put_elements(d, size_d);

    // Обязательное освобождение всей выделенной памяти (по 1-му фото)
    free(a);
    free(b);
    free(c);
    free(d);

    return 0;
}
