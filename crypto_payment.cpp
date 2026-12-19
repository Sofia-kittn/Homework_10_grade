#include "crypto_payment.h"

CryptoPayment::CryptoPayment(string owner, string wallet, double commission): Payment(owner, "crypto payment", commission), wallet(wallet){}

string CryptoPayment::get_wallet() {
    return wallet;
}

string CryptoPayment::name() {
    return "crypto";
}

double CryptoPayment::cnt_commission(double amount) {
    return amount * get_commission() + 5;
}
