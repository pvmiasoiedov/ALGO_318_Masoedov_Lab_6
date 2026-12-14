#include <iostream>
#include <limits>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Максимальний розмір масиву згідно з методичними вказівками (2..50)
const int MAX_N = 50;

// Функція безпечного введення цілого числа у діапазоні [minVal; maxVal]
int inputIntInRange(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Помилка! Введіть ціле число від " << minVal << " до " << maxVal << ".\n";
    }
}

// Функція безпечного введення дійсного числа
double inputDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Помилка! Введіть коректне дійсне число (через крапку).\n";
    }
}

// Функція введення розміру та елементів дійсного масиву з консолі
void inputArray(double arr[MAX_N], int& n) {
    n = inputIntInRange("Введіть кількість елементів масиву (2..50): ", 2, MAX_N);
    for (int i = 0; i < n; ++i) {
        arr[i] = inputDouble("Елемент [" + to_string(i + 1) + "]: ");
    }
}

// Функція виведення масиву у рядок в порядку зростання індексів
void outputArray(const double arr[MAX_N], int n, const string& label) {
    cout << label << endl;
    for (int i = 0; i < n; ++i) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// Функція аналізу масиву (Завдання 1 - Array36):
// шукає максимальний елемент, який не є ні локальним мінімумом, ні локальним максимумом.
// Повертає true, якщо такий елемент знайдено; інакше false і записує 0.0 у result.
bool findMaxNonExtremum(const double arr[MAX_N], int n, double& result) {
    bool found = false;

    for (int i = 0; i < n; ++i) {
        bool isLocalMin = false;
        bool isLocalMax = false;

        // Внутрішні елементи мають двох сусідів і можуть бути локальними екстремумами
        if (i > 0 && i < n - 1) {
            if (arr[i] < arr[i - 1] && arr[i] < arr[i + 1]) {
                isLocalMin = true;
            }
            if (arr[i] > arr[i - 1] && arr[i] > arr[i + 1]) {
                isLocalMax = true;
            }
        }

        // Якщо елемент не є ні локальним мінімумом, ні локальним максимумом
        if (!isLocalMin && !isLocalMax) {
            if (!found || arr[i] > result) {
                result = arr[i];
                found = true;
            }
        }
    }

    if (!found) {
        result = 0.0;
    }

    return found;
}

// Функція перетворення масиву (Завдання 2 - Array84):
// циклічний зсув елементів вліво на одну позицію без допоміжних масивів
void shiftLeftByOne(double arr[MAX_N], int n) {
    double firstElement = arr[0]; // Зберігаємо перший елемент (A1)
    for (int i = 0; i < n - 1; ++i) {
        arr[i] = arr[i + 1];      // Зсуваємо елементи вліво на 1 позицію
    }
    arr[n - 1] = firstElement;    // Перший елемент ставимо в кінець (AN)
}

// Завдання 1 (функція без параметрів)
void task1() {
    double arr[MAX_N];
    int n = 0;
    double maxVal = 0.0;

    cout << "\n--- Завдання 1 (Array36) ---\n";
    inputArray(arr, n);
    outputArray(arr, n, "Початковий масив:");

    bool found = findMaxNonExtremum(arr, n, maxVal);
    cout << "Результат: ";
    if (found) {
        cout << maxVal << endl;
    } else {
        // Виведення 0 як дійсного числа (0.0) згідно з умовою задачі
        cout << showpoint << 0.0 << noshowpoint << endl;
    }
}

// Завдання 2 (функція без параметрів)
void task2() {
    double arr[MAX_N];
    int n = 0;

    cout << "\n--- Завдання 2 (Array84) ---\n";
    inputArray(arr, n);
    outputArray(arr, n, "Заданий масив:");

    shiftLeftByOne(arr, n);
    outputArray(arr, n, "Змінений масив (зсув вліво на 1):");
}

int main() {
#ifdef _WIN32
    // Коректне відображення UTF-8 кирилиці у консолі Windows / Qt Creator
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    int choice;
    do {
        cout << "\n================ МЕНЮ ================\n";
        cout << "1 - Завдання 1 (Array36)\n";
        cout << "2 - Завдання 2 (Array84)\n";
        cout << "0 - Вихід\n";
        choice = inputIntInRange("Ваш вибір: ", 0, 2);

        switch (choice) {
            case 1:
                task1();
                break;
            case 2:
                task2();
                break;
            case 0:
                cout << "Роботу завершено.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}