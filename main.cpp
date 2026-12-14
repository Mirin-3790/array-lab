#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <algorithm>
#include <random>
#include <cstring>

using namespace std;

const int N = 100;

// функция для генерации случайного массива
void generateArray(int arr[]) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> d(-99, 99);
    
    for (int i = 0; i < N; i++) {
        arr[i] = d(gen);
    }
}

// вывод массива
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
        if ((i + 1) % 10 == 0) cout << endl; // перенос каждые 10 элементов
    }
    cout << endl;
}

// пузырьковая сортировка
void bubbleSort(int arr[]) {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// сортировка вставками
void insertionSort(int arr[]) {
    for (int i = 1; i < N; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// сортировка выбором
void selectionSort(int arr[]) {
    for (int i = 0; i < N - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < N; j++) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            int temp = arr[i];
            arr[i] = arr[minIdx];
            arr[minIdx] = temp;
        }
    }
}

// гномья сортировка
void gnomeSort(int arr[]) {
    int i = 0;
    while (i < N) {
        if (i == 0 || arr[i] >= arr[i - 1]) {
            i++;
        } else {
            int temp = arr[i];
            arr[i] = arr[i - 1];
            arr[i - 1] = temp;
            i--;
        }
    }
}

// поиск мин и макс за один проход
void findMinMax(int arr[], int &minVal, int &maxVal) {
    minVal = arr[0];
    maxVal = arr[0];
    for (int i = 1; i < N; i++) {
        if (arr[i] < minVal) minVal = arr[i];
        if (arr[i] > maxVal) maxVal = arr[i];
    }
}

// бинарный поиск
bool binarySearch(int arr[], int target) {
    int left = 0, right = N - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return true;
        if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return false;
}

// линейный поиск
bool linearSearch(int arr[], int target) {
    for (int i = 0; i < N; i++) {
        if (arr[i] == target) return true;
    }
    return false;
}

// проверка отсортированности (индивидуальное задание)
bool isSorted(int arr[]) {
    for (int i = 0; i < N - 1; i++) {
        if (arr[i] > arr[i + 1]) return false;
    }
    return true;
}

int main() {
    int arr[N];
    int sortedArr[N];
    int choice;
    
    // генерируем исходный массив
    generateArray(arr);
    
    while (true) {
        cout << "\n=== МЕНЮ ===" << endl;
        cout << "1. Создать новый массив" << endl;
        cout << "2. Вывести массив" << endl;
        cout << "3. Сортировки с замером времени" << endl;
        cout << "4. Поиск min/max" << endl;
        cout << "5. Среднее min/max и поиск совпадений" << endl;
        cout << "6. Подсчёт элементов меньше a и больше b" << endl;
        cout << "7. Бинарный и линейный поиск" << endl;
        cout << "8. Обмен элементов по индексам" << endl;
        cout << "9. Проверка отсортированности" << endl;
        cout << "0. Выход" << endl;
        cout << "Выбор: ";
        cin >> choice;
        
        if (choice == 0) break;
        
        switch (choice) {
            case 1: {
                generateArray(arr);
                cout << "Массив создан." << endl;
                break;
            }
            case 2: {
                printArray(arr, N);
                break;
            }
            case 3: {
                // копируем массив для каждой сортировки
                int temp[N];
                
                // пузырьковая
                memcpy(temp, arr, sizeof(arr));
                auto t1 = chrono::steady_clock::now();
                bubbleSort(temp);
                auto t2 = chrono::steady_clock::now();
                auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                cout << "Bubble sort: " << us << " мкс" << endl;
                
                // вставками
                memcpy(temp, arr, sizeof(arr));
                t1 = chrono::steady_clock::now();
                insertionSort(temp);
                t2 = chrono::steady_clock::now();
                us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                cout << "Insertion sort: " << us << " мкс" << endl;
                
                // выбором
                memcpy(temp, arr, sizeof(arr));
                t1 = chrono::steady_clock::now();
                selectionSort(temp);
                t2 = chrono::steady_clock::now();
                us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                cout << "Selection sort: " << us << " мкс" << endl;
                
                // гномья
                memcpy(temp, arr, sizeof(arr));
                t1 = chrono::steady_clock::now();
                gnomeSort(temp);
                t2 = chrono::steady_clock::now();
                us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                cout << "Gnome sort: " << us << " мкс" << endl;
                
                // быстрая (std::sort)
                memcpy(temp, arr, sizeof(arr));
                t1 = chrono::steady_clock::now();
                sort(temp, temp + N);
                t2 = chrono::steady_clock::now();
                us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                cout << "std::sort: " << us << " мкс" << endl;
                
                // сохраняем отсортированный массив для других пунктов
                memcpy(sortedArr, temp, sizeof(temp));
                break;
            }
            case 4: {
                int minVal, maxVal;
                
                // в неотсортированном
                auto t1 = chrono::steady_clock::now();
                findMinMax(arr, minVal, maxVal);
                auto t2 = chrono::steady_clock::now();
                auto us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                cout << "Неотсортированный: min=" << minVal << ", max=" << maxVal << ", время=" << us << " мкс" << endl;
                
                // в отсортированном (просто первый и последний)
                t1 = chrono::steady_clock::now();
                minVal = sortedArr[0];
                maxVal = sortedArr[N - 1];
                t2 = chrono::steady_clock::now();
                us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                cout << "Отсортированный: min=" << minVal << ", max=" << maxVal << ", время=" << us << " мкс" << endl;
                break;
            }
            case 5: {
                int minVal, maxVal;
                findMinMax(arr, minVal, maxVal);
                int avg = (minVal + maxVal) / 2;
                cout << "min=" << minVal << ", max=" << maxVal << ", среднее=" << avg << endl;
                
                // ищем индексы где элемент равен среднему
                cout << "Индексы элементов равных " << avg << ": ";
                int count = 0;
                for (int i = 0; i < N; i++) {
                    if (arr[i] == avg) {
                        cout << i << " ";
                        count++;
                    }
                }
                cout << endl << "Количество: " << count << endl;
                break;
            }
            case 6: {
                int a, b;
                cout << "Введите a: ";
                cin >> a;
                cout << "Введите b: ";
                cin >> b;
                
                // сначала нужно отсортировать
                memcpy(sortedArr, arr, sizeof(arr));
                sort(sortedArr, sortedArr + N);
                
                // подсчёт через бинарный поиск (lower_bound)
                int countLessA = lower_bound(sortedArr, sortedArr + N, a) - sortedArr;
                int countGreaterB = N - (upper_bound(sortedArr, sortedArr + N, b) - sortedArr);
                
                cout << "Элементов меньше " << a << ": " << countLessA << endl;
                cout << "Элементов больше " << b << ": " << countGreaterB << endl;
                break;
            }
            case 7: {
                int target;
                cout << "Введите число для поиска: ";
                cin >> target;
                
                // отсортируем для бинарного поиска
                memcpy(sortedArr, arr, sizeof(arr));
                sort(sortedArr, sortedArr + N);
                
                // бинарный поиск
                auto t1 = chrono::steady_clock::now();
                bool found1 = binarySearch(sortedArr, target);
                auto t2 = chrono::steady_clock::now();
                auto us1 = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                cout << "Бинарный поиск: " << (found1 ? "найден" : "не найден") << ", время=" << us1 << " мкс" << endl;
                
                // линейный поиск
                t1 = chrono::steady_clock::now();
                bool found2 = linearSearch(arr, target);
                t2 = chrono::steady_clock::now();
                auto us2 = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                cout << "Линейный поиск: " << (found2 ? "найден" : "не найден") << ", время=" << us2 << " мкс" << endl;
                break;
            }
            case 8: {
                int idx1, idx2;
                cout << "Введите первый индекс (0-" << N-1 << "): ";
                cin >> idx1;
                cout << "Введите второй индекс (0-" << N-1 << "): ";
                cin >> idx2;
                
                if (idx1 < 0 || idx1 >= N || idx2 < 0 || idx2 >= N) {
                    cout << "Неверный индекс!" << endl;
                    break;
                }
                
                cout << "До обмена: arr[" << idx1 << "]=" << arr[idx1] << ", arr[" << idx2 << "]=" << arr[idx2] << endl;
                
                // замер с усреднением (100000 итераций)
                int iterations = 100000;
                auto t1 = chrono::steady_clock::now();
                for (int i = 0; i < iterations; i++) {
                    int temp = arr[idx1];
                    arr[idx1] = arr[idx2];
                    arr[idx2] = temp;
                }
                auto t2 = chrono::steady_clock::now();
                auto totalUs = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                double avgUs = (double)totalUs / iterations;
                
                cout << "После обмена: arr[" << idx1 << "]=" << arr[idx1] << ", arr[" << idx2 << "]=" << arr[idx2] << endl;
                cout << "Среднее время обмена: " << avgUs << " мкс" << endl;
                break;
            }
            case 9: {
                // проверяем исходный массив
                bool sorted1 = isSorted(arr);
                cout << "Исходный массив " << (sorted1 ? "отсортирован" : "не отсортирован") << endl;
                
                // проверяем отсортированный
                memcpy(sortedArr, arr, sizeof(arr));
                sort(sortedArr, sortedArr + N);
                bool sorted2 = isSorted(sortedArr);
                cout << "После сортировки: " << (sorted2 ? "отсортирован" : "не отсортирован") << endl;
                break;
            }
            default:
                cout << "Неверный выбор!" << endl;
        }
    }
    
    cout << "Программа завершена." << endl;
    return 0;
}