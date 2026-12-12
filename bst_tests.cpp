#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "BST.h"

using namespace std;

TEST_CASE("check build Node & BinarySearchTree") {
    Node n(1);
    CHECK_EQ(n.val, 1);
    CHECK_EQ(n.left, nullptr);
    CHECK_EQ(n.right, nullptr);

    BinarySearchTree tree;
    REQUIRE(tree.empty());
    REQUIRE_EQ(tree.whatSize(), 0);
    CHECK_FALSE(tree.contains(1));
}

TEST_CASE("check insert & contains") {
    BinarySearchTree tree;

    tree.insert(50);
    REQUIRE_FALSE(tree.empty());
    REQUIRE_EQ(tree.whatSize(), 1);
    CHECK(tree.contains(50));
    CHECK_FALSE(tree.contains(10));

    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(-10);
    tree.insert(80);
    CHECK_EQ(tree.whatSize(), 7);
    CHECK_GT(tree.whatSize(), 0);

    CHECK(tree.contains(50));
    CHECK(tree.contains(30));
    CHECK(tree.contains(70));
    CHECK(tree.contains(20));
    CHECK(tree.contains(40));
    CHECK(tree.contains(-10));
    CHECK(tree.contains(80));
    CHECK_FALSE(tree.contains(999));
    CHECK_FALSE(tree.contains(0));

    tree.insert(30);
    tree.insert(50);
    CHECK_EQ(tree.whatSize(), 7);
    CHECK(tree.contains(30));
}

TEST_CASE("check erase") {
    BinarySearchTree tree;

    bool caught_empty = false;
    try {
        tree.erase(10);
    } catch (const char*) {
        caught_empty = true;
    }
    CHECK(caught_empty);

    tree.insert(100);
    REQUIRE_EQ(tree.whatSize(), 1);
    tree.erase(100);
    CHECK(tree.empty());
    CHECK_EQ(tree.whatSize(), 0);
    CHECK_FALSE(tree.contains(100));

    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(80);
    tree.insert(75);
    REQUIRE_EQ(tree.whatSize(), 7);

    bool caught_diff = true;
    try {
        tree.erase(999);
    } catch (const char*) {
        caught_diff = false;
    }
    CHECK(caught_diff);
    CHECK_EQ(tree.whatSize(), 7);

    tree.erase(20);
    CHECK_LT(tree.whatSize(), 7);
    CHECK_EQ(tree.whatSize(), 6);
    CHECK_FALSE(tree.contains(20));
    CHECK(tree.contains(30));
    CHECK(tree.contains(40));

    tree.insert(25);
    REQUIRE_EQ(tree.whatSize(), 7);
    tree.erase(50);
    CHECK_EQ(tree.whatSize(), 6);
    CHECK_FALSE(tree.contains(50));
    CHECK(tree.contains(30));
    CHECK(tree.contains(25));
    CHECK(tree.contains(40));
    CHECK(tree.contains(75));
    CHECK(tree.contains(80));

    tree.erase(30);
    tree.erase(25);
    tree.erase(40);
    tree.erase(75);
    tree.erase(80);
    tree.erase(70);
    CHECK(tree.empty());
    CHECK_EQ(tree.whatSize(), 0);
}