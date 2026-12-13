#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "map_s.h"
#include "map_s.cpp"
#include <string>

using namespace std;

TEST_CASE("check Node & SimMap") {
    Node<string, int> n("age", 19);
    CHECK_EQ(n.key, string("age"));
    CHECK_EQ(n.val, 19);
    CHECK_EQ(n.next, nullptr);
    CHECK_EQ(n.prev, nullptr);

    SimMap<string, int> mp;
    REQUIRE(mp.empty());
    REQUIRE_EQ(mp.what_size(), 0);
    CHECK_FALSE(mp.contains("age"));
}

TEST_CASE("check insert, contains, get_v") {
    SimMap<string, int> mp;

    bool caught_empty = false;
    try {
        mp.get_v("first");
    } catch (const char*) {
        caught_empty = true;
    }
    CHECK(caught_empty);

    mp.insert("first", 10);
    REQUIRE_FALSE(mp.empty());
    CHECK_EQ(mp.what_size(), 1);
    CHECK(mp.contains("first"));
    CHECK_EQ(mp.get_v("first"), 10);

    mp.insert("second", 20);
    mp.insert("third", -5);
    CHECK_EQ(mp.what_size(), 3);
    CHECK_GT(mp.what_size(), 1);

    CHECK(mp.contains("second"));
    CHECK(mp.contains("third"));
    CHECK_FALSE(mp.contains("unknown"));

    CHECK_EQ(mp.get_v("first"), 10);
    CHECK_EQ(mp.get_v("second"), 20);
    CHECK_EQ(mp.get_v("third"), -5);

    bool caught_dup = false;
    try {
        mp.insert("second", 999);
    } catch (const char*) {
        caught_dup = true;
    }
    CHECK(caught_dup);
    CHECK_EQ(mp.get_v("second"), 20);
}

TEST_CASE("check update") {
    SimMap<int, string> mp;

    bool caught_empty = false;
    try {
        mp.update(1, "one");
    } catch (const char*) {
        caught_empty = true;
    }
    CHECK(caught_empty);

    mp.insert(1, "one");
    mp.insert(2, "two");
    REQUIRE_EQ(mp.what_size(), 2);

    mp.update(1, "ONE");
    mp.update(2, "TWO");
    CHECK_EQ(mp.get_v(1), string("ONE"));
    CHECK_EQ(mp.get_v(2), string("TWO"));
    CHECK_NE(mp.get_v(1), string("one"));
    CHECK_EQ(mp.what_size(), 2);

    bool caught_missing = false;
    try {
        mp.update(99, "nine nine");
    } catch (const char*) {
        caught_missing = true;
    }
    CHECK(caught_missing);
}

TEST_CASE("check del") {
    SimMap<int, int> mp;

    bool caught_empty = false;
    try {
        mp.del(10);
    } catch (const char*) {
        caught_empty = true;
    }
    CHECK(caught_empty);

    mp.insert(67, 670);
    REQUIRE_EQ(mp.what_size(), 1);
    mp.del(67);
    CHECK(mp.empty());
    CHECK_EQ(mp.what_size(), 0);
    CHECK_FALSE(mp.contains(67));

    mp.insert(1, 100);
    mp.insert(2, 200);
    mp.insert(3, 300);
    mp.insert(4, 400);
    REQUIRE_EQ(mp.what_size(), 4);

    mp.del(2);
    CHECK_LT(mp.what_size(), 4);
    CHECK_EQ(mp.what_size(), 3);
    CHECK_FALSE(mp.contains(2));

    mp.del(1);
    CHECK_EQ(mp.what_size(), 2);
    CHECK_FALSE(mp.contains(1));

    mp.del(4);
    CHECK_EQ(mp.what_size(), 1);
    CHECK_FALSE(mp.contains(4));
    CHECK(mp.contains(3));
    CHECK_EQ(mp.get_v(3), 300);

    bool caught_deleted = false;
    try {
        mp.del(4);
    } catch (const char*) {
        caught_deleted = true;
    }
    CHECK(caught_deleted);
}
