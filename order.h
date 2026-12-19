#pragma once
#include <string>
#include <vector>
#include "payment.h"

using namespace std;

struct Item{
    string name;
    double price;

    Item(string name, double price);
};

class Order{
    vector<Item> items;
    double summary = 0.0;
    int cnt = 0;

    Payment* payment;

public:
    Order(Payment* payment = nullptr);

    void add_item(string name, double price);
    void set_payment(Payment* payment_t);

    double subtotal();
    double total();

    string receipt();
};