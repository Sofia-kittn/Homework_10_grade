#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "stack.h"

TEST_CASE("check build Node & Stack") {
    Node n_empty;
    CHECK_EQ(n_empty.value, 0);
    CHECK_EQ(n_empty.next, nullptr);
    CHECK_EQ(n_empty.prev, nullptr);

    Node n_first(10, nullptr, nullptr);
    Node n_second(20, &n_first, &n_empty);
    CHECK_EQ(n_second.value, 20);
    CHECK_EQ(n_second.next, &n_first);
    CHECK_EQ(n_second.prev, &n_empty);

    Stack st;
    REQUIRE(st.is_empty());
    REQUIRE_EQ(st.len(), 0);
}

TEST_CASE("check add & last_elem") {
    Stack st;

    bool caught_empty = false;
    try {
        st.last_elem();
    } catch (const char*) {
        caught_empty = true;
    }
    CHECK(caught_empty);

    st.add(10);
    REQUIRE_FALSE(st.is_empty());
    REQUIRE_EQ(st.len(), 1);
    CHECK_EQ(st.last_elem(), 10);

    st.add(20);
    CHECK_EQ(st.len(), 2);
    CHECK_GT(st.len(), 0);
    CHECK_EQ(st.last_elem(), 20);

    st.add(-5);
    CHECK_EQ(st.len(), 3);
    CHECK_EQ(st.last_elem(), -5);
    CHECK_EQ(st.last_elem(), -5);
    CHECK_EQ(st.len(), 3);
}

TEST_CASE("check pop_st") {
    Stack st;

    bool caught_empty = false;
    try {
        st.pop_st();
    } catch (const char*) {
        caught_empty = true;
    }
    CHECK(caught_empty);

    st.add(42);
    REQUIRE_EQ(st.len(), 1);
    CHECK(st.pop_st());
    CHECK(st.is_empty());
    CHECK_EQ(st.len(), 0);

    st.add(1);
    st.add(2);
    st.add(3);
    st.add(4);
    REQUIRE_EQ(st.len(), 4);
    CHECK_EQ(st.last_elem(), 4);

    CHECK(st.pop_st());
    CHECK_LT(st.len(), 4);
    CHECK_EQ(st.len(), 3);
    CHECK_EQ(st.last_elem(), 3);

    CHECK(st.pop_st());
    CHECK_EQ(st.len(), 2);
    CHECK_EQ(st.last_elem(), 2);

    CHECK(st.pop_st());
    CHECK_EQ(st.len(), 1);
    CHECK_EQ(st.last_elem(), 1);

    CHECK(st.pop_st());
    CHECK(st.is_empty());
    CHECK_EQ(st.len(), 0);

    bool caught_after = false;
    try {
        st.pop_st();
    } catch (const char*) {
        caught_after = true;
    }
    CHECK(caught_after);
}

TEST_CASE("check del_all") {
    Stack st;

    st.del_all();
    REQUIRE(st.is_empty());
    REQUIRE_EQ(st.len(), 0);

    st.add(10);
    st.add(20);
    st.add(30);
    st.add(40);
    REQUIRE_EQ(st.len(), 4);

    st.del_all();
    REQUIRE(st.is_empty());
    REQUIRE_EQ(st.len(), 0);

    bool caught_last = false;
    try {
        st.last_elem();
    } catch (const char*) {
        caught_last = true;
    }
    CHECK(caught_last);

    st.add(100);
    st.add(200);
    REQUIRE_FALSE(st.is_empty());
    CHECK_EQ(st.len(), 2);
    CHECK_EQ(st.last_elem(), 200);
    CHECK_NE(st.last_elem(), 100);
}