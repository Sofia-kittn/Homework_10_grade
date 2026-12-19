#include "card_payment.h"

CardPayment::CardPayment(string owner, string card, double commission) : Payment(owner, "card payment", commission), card(card){}

string CardPayment::get_card() {
    return card;
}

string CardPayment::name() {
    return "card";
}

double CardPayment::cnt_commission(double amount) {
    return amount * get_commission();
}
