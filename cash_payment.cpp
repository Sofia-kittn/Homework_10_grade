#include "cash_payment.h"

using namespace std;

CashPayment::CashPayment(string owner, double commission): Payment(owner, "cash payment", commission){}

string CashPayment::name() {
    return "cash";
}

double CashPayment::cnt_commission(double amount) {
    return 0;
}
