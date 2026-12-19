#pragma once
#include "payment.h"
#include <string>

using namespace std;

class CardPayment: public Payment{
    string card;
public:
    CardPayment(string owner, string card, double commission = 0.02);

    string get_card();

    string name() override;
    double cnt_commission(double amount) override;
};