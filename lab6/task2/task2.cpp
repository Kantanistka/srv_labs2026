#include <coroutine>
#include <iostream>
#include <ctime>
#include <thread>
#include <string>

struct promise_type //обещание
{
    int current_value = 0;//последнее переданное значение

    auto get_return_object()//дескриптор
    {
        return std::coroutine_handle<promise_type>::from_promise(*this);
    }

    std::suspend_always initial_suspend() { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() {}

    std::suspend_always yield_value(int value)//сохранение промежуточного значения и приостановка корутины
    {
        current_value = value;
        return {};
    }
};

struct task //обёртка для управления корутиной
{
    std::coroutine_handle<promise_type> handle;

    task(std::coroutine_handle<promise_type> h) : handle(h) {}
    ~task() { if (handle) handle.destroy(); } //освобождение ресурсов

    void resume() { handle.resume(); }
    bool done() const { return handle.done(); }
    int get_value() const { return handle.promise().current_value; } //получение текущего значения
};

namespace std //связывание типа task со нашей структурой promise_type
{
    template<>
    struct coroutine_traits<task, int>
    {
        using promise_type = ::promise_type;
    };
}

void wait_ms(int ms) //пауза на заданнео количество милисекунд
{
    clock_t start = clock();
    while (clock() - start < ms * CLOCKS_PER_SEC / 1000)
    {
        std::this_thread::yield();
    }
}

task long_computation(int steps)
{
    for (int i = 1; i <= steps; ++i)
    {
        wait_ms(50); //имитация длительных вычислений
        co_yield i; //передача номера этапа и приостановка
    }
    co_return; //завершение корутины
}

void print_progress(int current, int total, std::string myName)
{
    int percent = current * 100 / total;
    int bar_width = 50;
    int filled = percent * bar_width / 100;

    std::cout << "\r[";
    for (int i = 0; i < bar_width; ++i)
    {
        if (i < filled - 1)
            std::cout << myName[i % myName.length()];
        else if (i == filled - 1)
            std::cout << '>';
        else
            std::cout << ' ';
    }
    std::cout << "] " << percent << "%";
    std::cout.flush();
}

int main()
{
    std::string myName = "Lisaveta";

    const int TOTAL_STEPS = 100;
    auto coro = long_computation(TOTAL_STEPS); //создание корутины

    while (!coro.done())
    {
        coro.resume(); //возобновление корутины
        print_progress(coro.get_value(), TOTAL_STEPS, myName);
    }

    std::cout << "\nDONE" << std::endl;
    return 0;
}