#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "order.h"
#include "payment.h"
#include "card_payment.h"
#include "cash_payment.h"
#include "crypto_payment.h"

TEST_CASE("CardPayment") {
    CardPayment payment("Alice", "card number 12345");

    CHECK_EQ(payment.name(), "card");
    CHECK_EQ(payment.get_owner(), "Alice");
    CHECK_EQ(payment.get_type(), "card payment");
    CHECK_EQ(payment.get_card(), "card number 12345");
    CHECK_EQ(payment.get_commission(), 0.02);
    CHECK_EQ(payment.cnt_commission(100.0), 2);
}

TEST_CASE("CashPayment") {
    CashPayment payment("Bob");

    CHECK_EQ(payment.name(), "cash");
    CHECK_EQ(payment.get_owner(), "Bob");
    CHECK_EQ(payment.get_type(), "cash payment");
    CHECK_EQ(payment.get_commission(), 0.0);
    CHECK_EQ(payment.cnt_commission(100.0), 0.0);
}

TEST_CASE("CryptoPayment") {
    CryptoPayment payment("Candie", "wallet bam bam bam");

    CHECK_EQ(payment.name(), "crypto");
    CHECK_EQ(payment.get_owner(), "Candie");
    CHECK_EQ(payment.get_type(), "crypto payment");
    CHECK_EQ(payment.get_wallet(), "wallet bam bam bam");
    CHECK_EQ(payment.get_commission(), 0.01);
    CHECK_EQ(payment.cnt_commission(100.0), 6);
}