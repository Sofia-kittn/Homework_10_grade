#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "code.h"
#include <iostream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

TEST_CASE("Создание Node и List") {
    Node n_empty;
    CHECK_EQ(n_empty.value, 0);
    CHECK(n_empty.next == nullptr);
    CHECK(n_empty.prev == nullptr);

    Node n_val(42);
    CHECK_EQ(n_val.value, 42);
    CHECK(n_val.next == nullptr);
    CHECK(n_val.prev == nullptr);

    List list;
    REQUIRE(list.is_empty());
    REQUIRE(list.len() == 0);
    REQUIRE(list.is_empty());
}

TEST_CASE("elems check"){
    List list;

    vector<int> v_empty = list.elems();
    CHECK(v_empty.empty());
    CHECK_EQ((int)v_empty.size(), 0);

    list.push_back(42);
    vector<int> v_one = list.elems();
    REQUIRE(v_one.size() == 1);
    CHECK_EQ(v_one[0], 42);

    list.push_back(-7);
    list.push_back(42);
    list.push_front(100);
    vector<int> v_many = list.elems();
    REQUIRE((int)v_many.size() == list.len());
    REQUIRE(v_many.size() == 4);
    CHECK_EQ(v_many[0], 100);
    CHECK_EQ(v_many[1], 42);
    CHECK_EQ(v_many[2], -7);
    CHECK_EQ(v_many[3], 42);

    v_many[0] = 9999;
    REQUIRE_FALSE(list.is_in(9999));
    REQUIRE(list.is_in(100));
    CHECK_EQ(list.len(), 4);

    list.clear();
    CHECK(list.elems().empty());
}

TEST_CASE("проверяем push_back и push_front"){
    List list;

    list.push_back(10);
    REQUIRE_FALSE(list.is_empty());
    REQUIRE(list.len() == 1);
    CHECK_EQ(list.elems(), vector<int>{10});

    list.push_back(20);
    list.push_back(30);
    CHECK_EQ(list.len(), 3);
    CHECK_GT(list.len(), 0);
    CHECK_EQ(list.elems(), vector<int>{10, 20, 30});

    list.push_front(5);
    list.push_front(1);
    CHECK_EQ(list.len(), 5);
    CHECK_EQ(list.elems(), vector<int>{1, 5, 10, 20, 30});
}

TEST_CASE("check change") {
    List lst;

    bool caught_empty = false;
    try {
        lst.change(0, 100);
    } catch (const char*) {
        caught_empty = true;
    }
    CHECK(caught_empty);

    lst.push_back(10);
    lst.push_back(20);
    lst.push_back(30);
    REQUIRE(lst.len() == 3);

    CHECK(lst.change(0, 100));
    CHECK(lst.change(1, 200));
    CHECK(lst.change(2, 300));
    CHECK_EQ(lst.elems(), vector<int>{100, 200, 300});
}

TEST_CASE("check del_first & del_last") {
    List lst;

    bool caught_first = false;
    try {
        lst.del_first();
    } catch (const char*) {
        caught_first = true;
    }
    CHECK(caught_first);

    bool caught_last = false;
    try {
        lst.del_last();
    } catch (const char*) {
        caught_last = true;
    }
    CHECK(caught_last);

    lst.push_back(42);
    REQUIRE(lst.len() == 1);
    CHECK(lst.del_first());
    CHECK(lst.is_empty());
    CHECK_EQ(lst.len(), 0);

    lst.push_front(99);
    REQUIRE(lst.len() == 1);
    CHECK(lst.del_last());
    CHECK(lst.is_empty());

    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);
    lst.push_back(4);
    CHECK(lst.del_first());
    CHECK_NE(lst.len(), 4);
    CHECK_EQ(lst.elems(), vector<int>{2, 3, 4});

    CHECK(lst.del_last());
    CHECK_EQ(lst.elems(), vector<int>{2, 3});

    CHECK(lst.is_in(2, false));
    CHECK(lst.is_in(3, false));
    CHECK_FALSE(lst.is_in(1, false));
    CHECK_FALSE(lst.is_in(4, false));
}

TEST_CASE("check del_ind") {
    List lst;

    bool caught_empty = false;
    try {
        lst.del_ind(0);
    } catch (const char*) {
        caught_empty = true;
    }
    CHECK(caught_empty);

    lst.push_back(10);
    lst.push_back(20);
    lst.push_back(30);
    lst.push_back(40);
    lst.push_back(50);
    REQUIRE(lst.len() == 5);

    CHECK(lst.del_ind(2));
    CHECK_EQ(lst.elems(), vector<int>{10, 20, 40, 50});

    CHECK(lst.del_ind(0));
    CHECK_EQ(lst.elems(), vector<int>{20, 40, 50});

    CHECK(lst.del_ind(2));
    CHECK_EQ(lst.elems(), vector<int>{20, 40});
    CHECK_EQ(lst.len(), 2);

    CHECK(lst.is_in(20, false));
    CHECK(lst.is_in(40, false));

    bool caught_neg = false;
    try {
        lst.del_ind(-1);
    } catch (const char*) {
        caught_neg = true;
    }
    CHECK(caught_neg);

    bool caught_out = false;
    try {
        lst.del_ind(2);
    } catch (const char*) {
        caught_out = true;
    }
    CHECK(caught_out);
}

TEST_CASE("check del_val") {
    List lst;
    CHECK_FALSE(lst.del_val(10));

    lst.push_back(5);
    lst.push_back(10);
    lst.push_back(5);
    lst.push_back(20);
    lst.push_back(5);
    REQUIRE(lst.len() == 5);

    CHECK(lst.del_val(5));
    CHECK_EQ(lst.elems(), vector<int>{10, 5, 20, 5});

    CHECK_FALSE(lst.del_val(999));
    CHECK_EQ(lst.len(), 4);

    CHECK(lst.del_val(20));
    CHECK_EQ(lst.elems(), vector<int>{10, 5, 5});
    CHECK(lst.del_val(5));
    CHECK(lst.del_val(5));
    CHECK_EQ(lst.elems(), vector<int>{10});
    CHECK(lst.del_val(10));
    CHECK(lst.is_empty());
}

TEST_CASE("check del_all_val") {
    List lst;
    CHECK_FALSE(lst.del_all_val(7));

    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);
    CHECK_FALSE(lst.del_all_val(7));
    CHECK_EQ(lst.elems(), vector<int>{1, 2, 3});

    lst.clear();
    REQUIRE(lst.is_empty());
    lst.push_back(7);
    lst.push_back(7);
    lst.push_back(1);
    lst.push_back(7);
    lst.push_back(7);
    lst.push_back(2);
    lst.push_back(7);
    CHECK(lst.del_all_val(7));
    CHECK_EQ(lst.elems(), vector<int>{1, 2});
    CHECK_FALSE(lst.is_in(7));
    CHECK(lst.is_in(1, false));
    CHECK(lst.is_in(2, false));

    lst.clear();
    lst.push_back(4);
    lst.push_back(4);
    lst.push_back(4);
    lst.push_back(4);
    CHECK(lst.del_all_val(4));
    CHECK(lst.is_empty());
    CHECK_EQ(lst.len(), 0);
}

TEST_CASE("check is_in") {
    List lst;
    CHECK_FALSE(lst.is_in(10, true));
    CHECK_FALSE(lst.is_in(10, false));

    lst.push_back(10);
    lst.push_back(20);
    lst.push_back(30);
    lst.push_back(40);

    CHECK(lst.is_in(10));
    CHECK(lst.is_in(20, true));
    CHECK(lst.is_in(40, true));
    CHECK_FALSE(lst.is_in(99, true));

    CHECK(lst.is_in(10, false));
    CHECK(lst.is_in(20, false));
    CHECK(lst.is_in(40, false));
    CHECK_FALSE(lst.is_in(99, false));
}

TEST_CASE("check max") {
    List lst;

    bool caught_empty = false;
    try {
        lst.max();
    } catch (const char*) {
        caught_empty = true;
    }
    CHECK(caught_empty);

    lst.push_back(-50);
    CHECK_EQ(lst.max(), -50);

    lst.push_back(-10);
    lst.push_back(-100);
    CHECK_EQ(lst.max(), -10);
    CHECK_GT(lst.max(), -50);

    lst.push_back(250);
    CHECK_EQ(lst.max(), 250);

    lst.push_front(1000);
    CHECK_EQ(lst.max(), 1000);
    CHECK_NE(lst.max(), 250);
}

TEST_CASE("check clear") {
    List lst;
    lst.clear();
    REQUIRE(lst.is_empty());

    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);
    lst.push_back(4);
    lst.push_back(5);
    REQUIRE(lst.len() == 5);

    lst.clear();
    REQUIRE(lst.is_empty());
    REQUIRE(lst.len() == 0);

    lst.push_front(20);
    lst.push_front(10);
    lst.push_back(30);
    REQUIRE_FALSE(lst.is_empty());
    CHECK_EQ(lst.len(), 3);
    CHECK_EQ(lst.elems(), vector<int>{10, 20, 30});
    CHECK(lst.is_in(10, false));
}