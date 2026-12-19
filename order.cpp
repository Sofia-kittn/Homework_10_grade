#include "order.h"

Item::Item(string name, double price): name(name), price(price){}

Order::Order(Payment* payment): payment(payment){}

void Order::add_item(string name, double price) {
    cnt++;
    summary += price;

    items.push_back({name, price});
}

double Order::subtotal() {
    return summary;
}

double Order::total() {
    if(!payment) throw "choose payment type";
    return payment->cnt_commission(summary) + summary;
}

string Order::receipt() {
    if(!payment) throw "authorise";

    string ans = "Покупатель: " + payment->get_owner() + ", метод оплаты: " + payment->get_type() + ", стоимость покупки: " +
            to_string(subtotal()) + ", итоговая сумма: " + to_string(total());
    return ans;
}

void Order::set_payment(Payment *payment_t) {
    if(!payment_t) throw "insert payment type";
    payment = payment_t;
}

