#include <iostream>
#include <ctime>

long long factorial(int n) {
    long long result = 1;
    for (int i = 1; i <= n; ++i) result *= i;
    return result;
}

void runEx() {
    clock_t start = clock();

    for (int i = 0; i < 10000000; ++i) { // 10 млн раз 
        volatile long long val = factorial(10); // volatile, чтобы оптимизатор не удалил код
    }

    clock_t end = clock();
    double seconds = (double)(end - start) / CLOCKS_PER_SEC; // первод из тиков в секунды
    std::cout << "Time taken: " << seconds << " sec" << std::endl;
}

int main() {
    runEx();
}