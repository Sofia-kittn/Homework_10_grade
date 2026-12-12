#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "segment_tree.h"
#include <vector>

using namespace std;

TEST_CASE("check Node & SegmentTree") {
    Node n(2, 7);
    CHECK_EQ(n.l, 2);
    CHECK_EQ(n.r, 7);
    CHECK_EQ(n.val, 0);
    CHECK_EQ(n.ind, 0);
    CHECK_EQ(n.left, nullptr);
    CHECK_EQ(n.right, nullptr);

    vector<int> arr;
    SegmentTree st_empty(arr);

    bool caught_empty = false;
    try {
        st_empty.change(0, 10);
    } catch (const char*) {
        caught_empty = true;
    }
    CHECK(caught_empty);
}

TEST_CASE("check ans") {
    vector<int> arr = {1};
    SegmentTree st(arr);

    pair<int, int> res = st.ans(0, 1);
    CHECK_EQ(res.first, 1);
    CHECK_EQ(res.second, 0);

    st.change(0, -15);
    res = st.ans(0, 1);
    CHECK_EQ(res.first, -15);
    CHECK_EQ(res.second, 0);

    arr = {5, 12, -3, 12,  8, 20,  1};
    SegmentTree st1(arr);

    pair<int, int> full = st1.ans(0, 7);
    CHECK_EQ(full.first, 20);
    CHECK_EQ(full.second, 5);

    res = st1.ans(0, 5);
    CHECK_EQ(res.first, 12);
    CHECK_EQ(res.second, 1);

    pair<int, int> right = st1.ans(2, 5);
    CHECK_EQ(right.first, 12);
    CHECK_EQ(right.second, 3);

    pair<int, int> elem = st1.ans(2, 3);
    CHECK_EQ(elem.first, -3);
    CHECK_EQ(elem.second, 2);
    
    CHECK_EQ(st1.ans(0, 1).first, 5);
    CHECK_EQ(st1.ans(0, 1).second, 0);
    CHECK_EQ(st1.ans(6, 7).first, 1);
    CHECK_EQ(st1.ans(6, 7).second, 6);

    arr = {-100, -50, -5, -20, -5};
    SegmentTree st2(arr);

    res = st2.ans(0, 5);
    CHECK_EQ(res.first, -5);
    CHECK_EQ(res.second, 2);
    CHECK_GT(res.first, -50);

    pair<int, int> pref = st2.ans(0, 2);
    CHECK_EQ(pref.first, -50);
    CHECK_EQ(pref.second, 1);
}

TEST_CASE("check change") {
    vector<int> arr = {10, 20, 30, 40};
    SegmentTree st(arr);

    REQUIRE_EQ(st.ans(0, 4).first, 40);
    REQUIRE_EQ(st.ans(0, 4).second, 3);

    st.change(0, 100);
    CHECK_EQ(st.ans(0, 4).first, 100);
    CHECK_EQ(st.ans(0, 4).second, 0);
    CHECK_EQ(st.ans(1, 4).first, 40);
    CHECK_EQ(st.ans(1, 4).second, 3);

    st.change(0, 5);
    CHECK_LT(st.ans(0, 1).first, 10);
    CHECK_EQ(st.ans(0, 4).first, 40);
    CHECK_EQ(st.ans(0, 4).second, 3);

    st.change(1, 40);
    CHECK_EQ(st.ans(0, 4).first, 40);
    CHECK_EQ(st.ans(0, 4).second, 1);
    CHECK_NE(st.ans(0, 4).second, 3);

    bool caught_neg = false;
    try {
        st.change(-1, 50);
    } catch (const char*) {
        caught_neg = true;
    }
    CHECK(caught_neg);

    bool caught_out = false;
    try {
        st.change(5, 50);
    } catch (const char*) {
        caught_out = true;
    }
    CHECK(caught_out);
}