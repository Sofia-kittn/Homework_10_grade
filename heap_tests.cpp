#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "heap.h"

using namespace std;

TEST_CASE("check build Node & Heap, swap_v") {
    Node n_empty;
    CHECK_EQ(n_empty.val, 0);
    CHECK_EQ(n_empty.left, nullptr);
    CHECK_EQ(n_empty.right, nullptr);
    CHECK_EQ(n_empty.parent, nullptr);

    Node n_a(15);
    Node n_b(42);
    CHECK_EQ(n_a.val, 15);
    CHECK_EQ(n_b.val, 42);

    swap_v(&n_a, &n_b);
    CHECK_EQ(n_a.val, 42);
    CHECK_EQ(n_b.val, 15);

    Heap h;
    REQUIRE(h.empty());
    REQUIRE_EQ(h.what_size(), 0);
}

TEST_CASE("check insert & get_m") {
    Heap h;

    bool caught_empty = false;
    try {
        h.get_m();
    } catch (const char*) {
        caught_empty = true;
    }
    CHECK(caught_empty);

    h.insert(20);
    REQUIRE_FALSE(h.empty());
    REQUIRE_EQ(h.what_size(), 1);
    CHECK_EQ(h.get_m(), 20);

    h.insert(10);
    CHECK_EQ(h.what_size(), 2);
    CHECK_GT(h.what_size(), 0);
    CHECK_EQ(h.get_m(), 20);

    h.insert(50);
    CHECK_EQ(h.what_size(), 3);
    CHECK_EQ(h.get_m(), 50);

    h.insert(-15);
    h.insert(100);
    h.insert(35);
    CHECK_EQ(h.what_size(), 6);
    CHECK_EQ(h.get_m(), 100);
    CHECK_EQ(h.get_m(), 100);
    CHECK_EQ(h.what_size(), 6);
}

TEST_CASE("check del_m") {
    Heap h;

    bool caught_empty = false;
    try {
        h.del_m();
    } catch (const char*) {
        caught_empty = true;
    }
    CHECK(caught_empty);

    h.insert(77);
    REQUIRE_EQ(h.what_size(), 1);
    CHECK_EQ(h.del_m(), 77);
    CHECK(h.empty());
    CHECK_EQ(h.what_size(), 0);

    h.insert(30);
    h.insert(10);
    h.insert(50);
    h.insert(20);
    h.insert(50);
    h.insert(-5);
    h.insert(40);
    REQUIRE_EQ(h.what_size(), 7);

    CHECK_EQ(h.del_m(), 50);
    CHECK_LT(h.what_size(), 7);
    CHECK_EQ(h.what_size(), 6);
    CHECK_EQ(h.get_m(), 50);

    CHECK_EQ(h.del_m(), 50);
    CHECK_EQ(h.get_m(), 40);

    CHECK_EQ(h.del_m(), 40);
    CHECK_EQ(h.del_m(), 30);
    CHECK_EQ(h.del_m(), 20);
    CHECK_EQ(h.del_m(), 10);
    CHECK_EQ(h.del_m(), -5);

    CHECK(h.empty());
    CHECK_EQ(h.what_size(), 0);

    bool caught_after = false;
    try {
        h.del_m();
    } catch (const char*) {
        caught_after = true;
    }
    CHECK(caught_after);
}

TEST_CASE("empty heap") {
    Heap h;

    h.insert(5);
    h.insert(15);
    CHECK_EQ(h.del_m(), 15);
    CHECK_EQ(h.del_m(), 5);
    REQUIRE(h.empty());

    h.insert(-100);
    h.insert(-20);
    h.insert(-50);
    REQUIRE_FALSE(h.empty());
    CHECK_EQ(h.what_size(), 3);
    CHECK_EQ(h.get_m(), -20);
    CHECK_NE(h.get_m(), -100);
    CHECK_EQ(h.del_m(), -20);
    CHECK_EQ(h.del_m(), -50);
    CHECK_EQ(h.del_m(), -100);
    CHECK(h.empty());
}
