#include <iostream>
#include <thread>
#include <string>
#include <ctime>

using namespace std;

//функция для потоков, вычисляющая факториал
void Func(string name)
{
    int iterations = 10000000;

    volatile long long result = 1;

    for (int k = 0; k < iterations; ++k) {
        result = 1; //сброс значения перед каждым вычислением
        //вычисление 10!
        for (int i = 1; i <= 10; ++i) {
            result *= i;
        }
    }
}

int main() {
    //1 последовательный запуск 
    clock_t startSeq = clock();
    Func("Seq1");
    Func("Seq2");
    clock_t endSeq = clock();
    cout << "Sequential time: " << (double)(endSeq - startSeq) / CLOCKS_PER_SEC << " sec" << endl;

    //2 параллельный запуск
    clock_t startPar = clock();
    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");

    thread1.join();
    thread2.join();

    clock_t endPar = clock();
    cout << "Parallel time: " << (double)(endPar - startPar) / CLOCKS_PER_SEC << " sec" << endl;

    system("pause");
}