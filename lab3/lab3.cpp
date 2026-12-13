#include <iostream>
#include <thread>
#include <mutex>
#include <string>

std::mutex m;
int coins = 101;
int Bob_coins = 0;
int Tom_coins = 0;

void coin_sharing(std::string name, int& my_coins, int& other_coins)
{
    while (true)
    {
        m.lock();

        if (coins == 0) { //если монеты - ВСЁ
            m.unlock();
            break;
        }

        //последняя монета достаётся покойнику
        if (coins == 1 && my_coins == other_coins) {
            m.unlock();
            break;
        }

        //если у меня больше подельника жду его хода
        if (my_coins > other_coins) {
            m.unlock();
            continue;
        }

        coins--;
        my_coins++;

        std::cout << name << " : " << my_coins << " " << other_coins
            << " | dead man: " << coins << std::endl;

        m.unlock();
    }
}

int main()
{
    std::thread t1(coin_sharing, "Bob", std::ref(Bob_coins), std::ref(Tom_coins));
    std::thread t2(coin_sharing, "Tom", std::ref(Tom_coins), std::ref(Bob_coins));

    t1.join();
    t2.join();

    std::cout << "\n--- Result ---" << std::endl;
    std::cout << "Bob coins: " << Bob_coins << std::endl;
    std::cout << "Tom coins: " << Tom_coins << std::endl;
    std::cout << "Coins left (Dead Man's): " << coins << std::endl;
    std::cout << "Total sum: " << Bob_coins + Tom_coins + coins << std::endl;
}
