#pragma once
#include "payment.h"
#include <string>

using namespace std;

class CryptoPayment: public Payment{
    string wallet;
public:
    CryptoPayment(string owner, string wallet, double commission = 0.01);

    string get_wallet();

    string name() override;
    double cnt_commission(double amount) override;
};