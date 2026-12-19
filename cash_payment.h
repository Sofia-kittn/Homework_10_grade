#pragma once
#include "payment.h"
#include <string>

using namespace std;

class CashPayment: public Payment{
public:
    CashPayment(string owner, double commission = 0.0);

    string name() override;
    double cnt_commission(double amount) override;
};