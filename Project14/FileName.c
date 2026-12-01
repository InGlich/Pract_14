#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

#define N 1000

// Заполнение массива значениями функции из практической 8
double* full_elements(double* ptr_array, int n) {
    double start = 0.2;
    double end = 2.2;
    double h = (end - start) / (n - 1);

    for (int i = 0; i < n; i++) {
        double x = start + i * h;
        ptr_array[i] = 1.8 * x * x - sin(10 * x);
    }
    return ptr_array;
}

// Вывод элементов массива
int put_elements(double* ptr_array, int n) {
    for (int i = 0; i < n; i++) {
        printf("[%d] = %.6f\n", i, ptr_array[i]);
    }
    return n;
}

// Замена отрицательных элементов нулями
double* calc_elements(double* ptr_array, int n) {
    for (int i = 0; i < n; i++) {
        if (ptr_array[i] < 0) {
            ptr_array[i] = 0;
        }
    }
    return ptr_array;
}

// Сумма от begin до end включительно
double sum_elements(double* ptr_array, int begin, int end) {
    double sum = 0;
    for (int i = begin; i <= end; i++) {
        sum += ptr_array[i];
    }
    return sum;
}

// Поиск элемента по значению
int find_element(double* ptr_array, int n, double element) {
    for (int i = 0; i < n; i++) {
        if (fabs(ptr_array[i] - element) < 0.000001) {
            return i;
        }
    }
    return -1;
}

// Вариант 27: сумма (type = 1) или произведение (type = 2)
// элементов между первым минимумом и первым максимумом
double function(double* ptr_array, int n, int type) {
    int min_index = 0;
    int max_index = 0;

    for (int i = 1; i < n; i++) {
        if (ptr_array[i] < ptr_array[min_index]) {
            min_index = i;
        }
        if (ptr_array[i] > ptr_array[max_index]) {
            max_index = i;
        }
    }

    int begin = min_index;
    int end = max_index;
    if (begin > end) {
        int temp = begin;
        begin = end;
        end = temp;
    }

    // Между минимумом и максимумом нет элементов
    if (end - begin <= 1) {
        return NAN;
    }

    if (type != 1 && type != 2) {
        return NAN;
    }

    double result = (type == 1) ? 0 : 1;
    for (int i = begin + 1; i < end; i++) {
        if (type == 1) {
            result += ptr_array[i];
        }
        else {
            result *= ptr_array[i];
        }
    }
    return result;
}

int main(void) {
    setlocale(LC_ALL, "RUS");

    double array[N];
    double changed[N];
    int size;

    printf("Практическая работа №14\n");
    printf("Введите размер массива (от 2 до %d): ", N);
    if (scanf("%d", &size) != 1 || size < 2 || size > N) {
        printf("Неверный размер массива.\n");
        return 1;
    }

    // Задание 1
    full_elements(array, size);
    printf("\nЗадание 1. Исходный массив:\n");
    put_elements(array, size);

    for (int i = 0; i < size; i++) {
        changed[i] = array[i];
    }
    calc_elements(changed, size);
    printf("\nМассив после замены отрицательных чисел нулями:\n");
    put_elements(changed, size);

    // Задание 2
    int begin, end;
    double element;
    printf("\nЗадание 2\n");
    printf("Введите начальный и конечный индексы: ");
    if (scanf("%d %d", &begin, &end) != 2 ||
        begin < 0 || end >= size || begin > end) {
        printf("Неверные индексы.\n");
        return 1;
    }
    printf("Сумма от %d до %d = %.6f\n",
        begin, end, sum_elements(array, begin, end));

    printf("Введите число для поиска: ");
    if (scanf("%lf", &element) != 1) {
        printf("Ошибка ввода.\n");
        return 1;
    }
    int index = find_element(array, size, element);
    if (index == -1) {
        printf("Элемент не найден.\n");
    }
    else {
        printf("Элемент найден по индексу %d.\n", index);
    }

    // Задание 3
    int type;
    printf("\nЗадание 3. Вариант 27\n");
    printf("1 - сумма между минимумом и максимумом\n");
    printf("2 - произведение между минимумом и максимумом\n");
    printf("Выберите операцию: ");
    if (scanf("%d", &type) != 1 || (type != 1 && type != 2)) {
        printf("Неверный выбор.\n");
        return 1;
    }

    int min_index = 0;
    int max_index = 0;
    for (int i = 1; i < size; i++) {
        if (array[i] < array[min_index]) min_index = i;
        if (array[i] > array[max_index]) max_index = i;
    }
    printf("Минимум: %.6f (индекс %d)\n", array[min_index], min_index);
    printf("Максимум: %.6f (индекс %d)\n", array[max_index], max_index);

    double answer = function(array, size, type);
    if (isnan(answer)) {
        printf("Между минимумом и максимумом нет элементов.\n");
    }
    else if (type == 1) {
        printf("Сумма элементов между ними = %.6f\n", answer);
    }
    else {
        printf("Произведение элементов между ними = %.6f\n", answer);
    }

    return 0;
}
