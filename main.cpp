#include <iostream>
#include <vector>
#include <cmath>
#include <cassert>

class AlgorithmUtils {
public:
    // 1. Пошук мінімального елементу масиву позитивних чисел
    // Повертає -1, якщо масив порожній або містить непозитивні числа (<= 0)
    static int findMinPositive(const std::vector<int>& arr) {
        if (arr.empty()) {
            return -1;
        }
        int minVal = arr[0];
        for (int item : arr) {
            if (item <= 0) {
                return -1; // Негативний сценарій: елемент не є позитивним
            }
            if (item < minVal) {
                minVal = item;
            }
        }
        return minVal;
    }

    // 2. Розрахунок суми елементів масиву, який може складатися лише з від'ємних чисел
    // Повертає -1 у разі помилки (масив порожній або містить числа >= 0)
    static int sumNegativeArray(const std::vector<int>& arr) {
        if (arr.empty()) {
            return -1;
        }
        int sum = 0;
        for (int item : arr) {
            if (item >= 0) {
                return -1; // Негативний сценарій: елемент не є від'ємним
            }
            sum += item;
        }
        return sum;
    }

    // 3. Алгоритм розрахунку N-го елементу послідовності Фібоначчі (F0 = 0, F1 = 1)
    // Повертає -1, якщо індекс N від'ємний
    static long long fibonacci(int n) {
        if (n < 0) {
            return -1; // Негативний сценарій: від'ємний індекс
        }
        if (n == 0) return 0;
        if (n == 1) return 1;

        long long prev = 0;
        long long curr = 1;
        for (int i = 2; i <= n; ++i) {
            long long next = prev + curr;
            prev = curr;
            curr = next;
        }
        return curr;
    }

    // 4. Алгоритм розрахунку сили струму на ділянці кола (закон Ома: I = U / R)
    // Повертає -1.0, якщо опір R <= 0 або напруга U < 0
    static double calculateCurrent(double voltage, double resistance) {
        if (resistance <= 0.0 || voltage < 0.0) {
            return -1.0; // Негативний сценарій: некоректні параметри кола
        }
        return voltage / resistance;
    }
};

// ==================== Модульні тести (Unit Tests) ====================

void findMinPositive_correctSearch_p() {
    std::vector<int> testArray = {15, 4, 28, 2, 9};
    assert(AlgorithmUtils::findMinPositive(testArray) == 2);
    std::cout << "[PASS] findMinPositive_correctSearch_p\n";
}

void findMinPositive_nonPositiveOrEmptyInput_n() {
    std::vector<int> withNegative = {10, -5, 3};
    std::vector<int> withZero = {0, 4, 7};
    std::vector<int> emptyArray = {};
    assert(AlgorithmUtils::findMinPositive(withNegative) == -1);
    assert(AlgorithmUtils::findMinPositive(withZero) == -1);
    assert(AlgorithmUtils::findMinPositive(emptyArray) == -1);
    std::cout << "[PASS] findMinPositive_nonPositiveOrEmptyInput_n\n";
}

void sumNegativeArray_correctSum_p() {
    std::vector<int> testArray = {-4, -7, -2};
    assert(AlgorithmUtils::sumNegativeArray(testArray) == -13);
    std::cout << "[PASS] sumNegativeArray_correctSum_p\n";
}

void sumNegativeArray_nonNegativeOrEmptyInput_n() {
    std::vector<int> withPositive = {-4, 5, -2};
    std::vector<int> withZero = {-4, 0, -2};
    std::vector<int> emptyArray = {};
    assert(AlgorithmUtils::sumNegativeArray(withPositive) == -1);
    assert(AlgorithmUtils::sumNegativeArray(withZero) == -1);
    assert(AlgorithmUtils::sumNegativeArray(emptyArray) == -1);
    std::cout << "[PASS] sumNegativeArray_nonNegativeOrEmptyInput_n\n";
}

void fibonacci_validIndex_p() {
    assert(AlgorithmUtils::fibonacci(0) == 0);
    assert(AlgorithmUtils::fibonacci(1) == 1);
    assert(AlgorithmUtils::fibonacci(7) == 13);
    std::cout << "[PASS] fibonacci_validIndex_p\n";
}

void fibonacci_negativeIndex_n() {
    assert(AlgorithmUtils::fibonacci(-5) == -1);
    std::cout << "[PASS] fibonacci_negativeIndex_n\n";
}

void calculateCurrent_validParams_p() {
    double result = AlgorithmUtils::calculateCurrent(12.0, 4.0);
    assert(std::abs(result - 3.0) < 0.0001);
    std::cout << "[PASS] calculateCurrent_validParams_p\n";
}

void calculateCurrent_invalidParams_n() {
    assert(std::abs(AlgorithmUtils::calculateCurrent(12.0, 0.0) - (-1.0)) < 0.0001);
    assert(std::abs(AlgorithmUtils::calculateCurrent(12.0, -5.0) - (-1.0)) < 0.0001);
    assert(std::abs(AlgorithmUtils::calculateCurrent(-12.0, 4.0) - (-1.0)) < 0.0001);
    std::cout << "[PASS] calculateCurrent_invalidParams_n\n";
}

int main() {
    findMinPositive_correctSearch_p();
    findMinPositive_nonPositiveOrEmptyInput_n();
    sumNegativeArray_correctSum_p();
    sumNegativeArray_nonNegativeOrEmptyInput_n();
    fibonacci_validIndex_p();
    fibonacci_negativeIndex_n();
    calculateCurrent_validParams_p();
    calculateCurrent_invalidParams_n();

    std::cout << "\nAll 8 unit tests passed successfully!\n";
    return 0;
}
