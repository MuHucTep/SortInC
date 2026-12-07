#include "mylib.h"

// Проверка: отсортирован ли по возрастанию?

bool isSortedArr(int* arr, size_t size) {
    if (arr == NULL || size < 2) {
        return true;
    }

    for (size_t i = 0; i < size - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return false;
        }
    }
    return true;
}

// Создание массива с случайными элементами в указанном диапозоне

int* createRandArr(size_t size, int randMin, int randMax, int type) {
    if (randMin > randMax || size == 0) {
        return NULL;
    }

    int* arr = (int*)malloc(size * sizeof(int));

    if (arr == NULL) {
        return NULL;
    }

    double step = (double)(randMax - randMin) / (size - 1);

    if (type == 1 && size > 1) {
        for (int i = 0; i < size; i++) {
            arr[i] = randMin + (int)(i * step + 0.5);
        }
    }
    else if (type == -1 && size > 1) {
        for (int i = size - 1; i >= 0; i--) {
            arr[i] = randMax - (int)(i * step + 0.5);
        }
    }
    else {
        for (size_t i = 0; i < size; i++) {
            arr[i] = randMin + rand() % (randMax - randMin + 1);
        }
    }

    return arr;
}

// Алгоритм простейшей сортировки

void stupidSortASC(int* arr, size_t size) {
    if (arr == NULL || size < 2) {
        return;
    }

    int tmp;

    for (int i = 0; i < size - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            tmp = arr[i + 1]; arr[i + 1] = arr[i]; arr[i] = tmp;
            i = -1;
        }
    }
}

// Идея алгоритма обменной сортировки

void bubbleSortASC(int* arr, size_t size) {
    if (arr == NULL || size < 2) {
        return;
    }

    bool needRepeat = true;
    int tmp;

    while (needRepeat) {
        needRepeat = false;
        for (size_t i = 0; i < size - 1; i++) {
            if (arr[i] > arr[i + 1]) {
                tmp = arr[i + 1]; arr[i + 1] = arr[i]; arr[i] = tmp;
                needRepeat = true;
            }
        }
    }
}

// Идея алгоритма упорядочения вставками

void insertionSortASC(int* arr, size_t size) {
    if (arr == NULL || size < 2) {
        return;
    }

    for (size_t i = 1; i < size; i++) {
        int key = arr[i];
        size_t j = i;

        while (j > 0 && arr[j - 1] > key) {
            arr[j] = arr[j - 1];
            j--;
        }
        arr[j] = key;
    }
}

// Идея алгоритма упорядочения выбором

void selectionSortASC(int* arr, size_t size) {
    if (arr == NULL || size < 2) {
        return;
    }

    size_t maxIndex = 0;
    size_t sortedPartIndex = size - 1;

    for (int i = 0; sortedPartIndex > 0; i++) {
        if (arr[i] > arr[maxIndex]) {
            maxIndex = i;
        }

        if (i == (int)sortedPartIndex) {
            int tmp = arr[sortedPartIndex]; arr[sortedPartIndex] = arr[maxIndex]; arr[maxIndex] = tmp;
            sortedPartIndex--;
            maxIndex = 0;
            i = -1;
        }
    }
}

// Идея алгоритма упорядочения слиянием

void merge(int arr[], int left, int mid, int right);

void mergeSortASC(int arr[], int left, int right) {
    if (left < right) {

        // Нахождение середины 
        int mid = left + (right - left) / 2;

        // Дальнейшее дробление подмассивов
        mergeSortASC(arr, left, mid);
        mergeSortASC(arr, mid + 1, right);

        // Объединение подмассива в сортированный массив
        merge(arr, left, mid, right);
    }
}

void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    // Создание подмассивов
    int* leftArr = (int*)malloc(n1 * sizeof(int));
    int* rightArr = (int*)malloc(n2 * sizeof(int));

    // Вставка данных в подмассивы
    for (i = 0; i < n1; i++)
        leftArr[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        rightArr[j] = arr[mid + 1 + j];

    // Объединение массивов в сортированным порядке
    i = 0;
    j = 0;
    k = left;
    while (i < n1 && j < n2) {
        if (leftArr[i] <= rightArr[j]) {
            arr[k] = leftArr[i];
            i++;
        }
        else {
            arr[k] = rightArr[j];
            j++;
        }
        k++;
    }

    // Вставка оставшихся элементов левого массива, если есть
    while (i < n1) {
        arr[k] = leftArr[i];
        i++;
        k++;
    }

    free(leftArr);

    // Вставка оставшихся элементов левого массива, если есть
    while (j < n2) {
        arr[k] = rightArr[j];
        j++;
        k++;
    }

    free(rightArr);

}