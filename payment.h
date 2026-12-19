#pragma once
#include <string>

using namespace std;

class Payment{
    string owner;
    string type;
    double commission = 0;
public:
    Payment(string owner, string type, double commission);
    virtual ~Payment() = default;

    string get_owner();
    string get_type();
    double get_commission();

    virtual double cnt_commission(double amount) = 0;
    virtual string name() = 0;
};