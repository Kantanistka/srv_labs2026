#include <iostream>
#include <thread>
#include <mutex>
#include <string>
#include <ctime>

using namespace std;

std::mutex m; //глобальный мютекс

void Func(string name)
{
    long double i = 0;

    clock_t start = clock(); //засекаем время начала

    //цикл выполняется, пока не пройдет 1 сек
    while (true) {
        clock_t current = clock();
        double proshlo = (double)(current - start) / CLOCKS_PER_SEC;

        if (proshlo >= 1.0) {
            break;
        }

        i += 1e-9;
    }

    m.lock();//захватили
    std::cout << name << ": " << i << std::endl;
    m.unlock();//освободили
}

int main()
{
    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");
    std::thread thread3(Func, "t3");

    thread1.join();
    thread2.join();
    thread3.join();

    system("pause");
}