#include "Bankomat.h"
#include <map>
#include <functional> 

using namespace std;

Bankomat::Bankomat(int b5000, int b2000, int b1000, int b500, int b200, int b100)
{
    banknotes.Load(b5000, b2000, b1000, b500, b200, b100);
}

void Bankomat::LoadBanknotes(int b5000, int b2000, int b1000, int b500, int b200, int b100)
{
    banknotes.Load(b5000, b2000, b1000, b500, b200, b100);
}

void Bankomat::Deconstruct(int& b5000, int& b2000, int& b1000, int& b500, int& b200, int& b100)
{
    b5000 = banknotes.money5000;
    b2000 = banknotes.money2000;
    b1000 = banknotes.money1000;
    b500 = banknotes.money500;
    b200 = banknotes.money200;
    b100 = banknotes.money100;
}

Banknotes Bankomat::giveOutCash(int cash)
{
    Banknotes tmp = banknotes;

    map<int, int> result;

    map<int, int*, greater<int>> denomMap = {
        {5000, &tmp.money5000},
        {2000, &tmp.money2000},
        {1000, &tmp.money1000},
        {500,  &tmp.money500},
        {200,  &tmp.money200},
        {100,  &tmp.money100}
    };

    for (const auto& pair : denomMap) {
        if (cash <= 0) break;
        int denomination = pair.first;
        int* availablePtr = pair.second;
        int available = *availablePtr;
        int need = cash / denomination;
        int giveMoney = (need < available) ? need : available;

        if (giveMoney > 0) {
            result[denomination] = giveMoney;
            cash -= giveMoney * denomination;
            *availablePtr -= giveMoney;
        }
    }

    if (cash == 0) {
        banknotes = tmp;
        // Преобразуем результат в Banknotes в правильном порядке
        return Banknotes(
            result[5000],
            result[2000],
            result[1000],
            result[500],
            result[200],
            result[100]
        );
    }
    return Banknotes(0, 0, 0, 0, 0, 0);
}