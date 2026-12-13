#include <iostream>
#include <thread>
#include <atomic>
#include <string>
#include <ctime>

using namespace std;

//cобственный мьютекс на основе атомарной переменной и compare_exchange
class MyMutex {
private:
    atomic<bool> _locked; //false = свободен, true = захвачен

public:
    MyMutex() : _locked(false) {}

    void lock() {
        bool expected = false;

        while (!_locked.compare_exchange_weak(expected, true, memory_order_acquire)) {
            expected = false;
            this_thread::yield();
        }
    }

    void unlock() {
        _locked.store(false, memory_order_release);
    }
};

MyMutex m;

bool game_running = true;
string game_result = "";

int dishes[3];
int eaten_count[3];

bool fat_men_turn_flags[3] = { true, true, true };

int GLUTTONY = 0;
int EFFICIENCY = 0;

clock_t start_time;
const int TIMEOUT_SECONDS = 5;
const int MAX_EAT_LIMIT = 10000;


void Cook()
{
    while (true)
    {
        m.lock();

        if (!game_running) {
            m.unlock();
            return;
        }

        if (clock() - start_time >= TIMEOUT_SECONDS * CLOCKS_PER_SEC) {
            game_running = false;
            game_result = "Кук уволился сам! (Прошло 5 дней)";
            m.unlock();
            return;
        }

        for (int i = 0; i < 3; i++) {
            if (dishes[i] <= 0) {
                game_running = false;
                game_result = "Кука уволили! (Тарелка " + to_string(i + 1) + " пуста)";
                m.unlock();
                return;
            }
        }

        bool all_exploded = true;
        for (int i = 0; i < 3; i++) {
            if (eaten_count[i] <= MAX_EAT_LIMIT) {
                all_exploded = false;
            }
        }
        if (all_exploded) {
            game_running = false;
            game_result = "Кук не получил зарплату! (Все толстяки лопнули)";
            m.unlock();
            return;
        }

        bool all_ready = true;
        for (int i = 0; i < 3; i++) {
            if (!fat_men_turn_flags[i] && eaten_count[i] <= MAX_EAT_LIMIT) {
                all_ready = false;
            }
        }

        if (all_ready) {
            for (int i = 0; i < 3; i++) {
                dishes[i] += EFFICIENCY;
                fat_men_turn_flags[i] = false;
            }
        }

        m.unlock();
        this_thread::yield();
    }
}

void FatMan(int id)
{
    while (true)
    {
        m.lock();

        if (!game_running) {
            m.unlock();
            return;
        }

        if (!fat_men_turn_flags[id] && eaten_count[id] <= MAX_EAT_LIMIT) {
            dishes[id] -= GLUTTONY;
            eaten_count[id] += GLUTTONY;
            fat_men_turn_flags[id] = true;
        }

        m.unlock();
        this_thread::yield();
    }
}


void RunSimulation(string name, int gluttony_val, int efficiency_val)
{
    GLUTTONY = gluttony_val;
    EFFICIENCY = efficiency_val;
    game_running = true;
    game_result = "";

    for (int i = 0; i < 3; i++) {
        dishes[i] = 3000;
        eaten_count[i] = 0;
        fat_men_turn_flags[i] = true;
    }

    cout << name << endl;
    cout << "Gluttony: " << GLUTTONY << ", Efficiency: " << EFFICIENCY << endl;

    start_time = clock();

    thread cook(Cook);
    thread t1(FatMan, 0);
    thread t2(FatMan, 1);
    thread t3(FatMan, 2);

    cook.join();
    t1.join();
    t2.join();
    t3.join();

    cout << "ИТОГ: " << game_result << endl;
    cout << "Статистика:" << endl;
    for (int i = 0; i < 3; i++) {
        cout << "  Толстяк " << i + 1 << ": съел " << eaten_count[i]
            << ", в тарелке " << dishes[i] << endl;
    }
    cout << endl;
}


int main()
{
    setlocale(LC_ALL, "RU");

    RunSimulation("Сценарий 1 (Кука уволили)", 100, 10);

    RunSimulation("Сценарий 2 (Все лопнули)", 200, 200);

    RunSimulation("Сценарий 3 (Кук уволился сам)", 0, 1);

    system("pause");
}