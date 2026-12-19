#include <iostream>
#include "card_payment.h"
#include "cash_payment.h"
#include "crypto_payment.h"
#include "order.h"

using namespace std;

int main(){
    Order order;

    order.add_item("kasha", 39.99);
    order.add_item("vidio-card", 40000.2);

    CardPayment first("Alice", "card number 12345");
    CashPayment second("Bob");
    CryptoPayment third("Candie", "wallet bam bam bam");

    order.set_payment(&first);
    cout << order.receipt() << '\n';
    order.set_payment(&second);
    cout << order.receipt() << '\n';
    order.set_payment(&third);
    cout << order.receipt() << '\n';

    Order crash;
    crash.add_item("test", 52.67);
    try{
        cout << crash.receipt();
    }catch(const char*){
        cout << "you did not authorise";
    }
}