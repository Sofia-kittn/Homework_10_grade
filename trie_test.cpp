#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "trie.h"
#include <vector>
#include <string>

using namespace std;

TEST_CASE("check build Node & Trie") {
    Node n_empty;
    CHECK_EQ(n_empty.val, int(' '));
    CHECK_FALSE(n_empty.is_end);
    CHECK_EQ(n_empty.cnt_v, 0);
    REQUIRE_EQ((int)n_empty.children.size(), 26);
    for(int i = 0; i < 26; i++){
        CHECK_EQ(n_empty.children[i], nullptr);
    }

    Node n_char('k');
    CHECK_EQ(n_char.val, int('k'));
    CHECK_FALSE(n_char.is_end);
    CHECK_EQ(n_char.cnt_v, 0);
    CHECK_EQ((int)n_char.children.size(), 26);

    Trie tr;
    string w = "apple";
    CHECK_FALSE(tr.contains(w));
    CHECK_FALSE(tr.starts_with(w));
    CHECK(tr.sort_words().empty());
}

TEST_CASE("check insert & contains") {
    Trie tr;

    string w_apple = "apple", w_app = "app",w_orange = "orange", w_banana = "banana", w_apples = "apples";

    tr.insert(w_apple);
    CHECK(tr.contains(w_apple));
    CHECK_FALSE(tr.contains(w_app));
    CHECK_FALSE(tr.contains(w_apples));
    CHECK_FALSE(tr.contains(w_banana));

    tr.insert(w_app);
    tr.insert(w_orange);
    tr.insert(w_banana);

    CHECK(tr.contains(w_app));
    CHECK(tr.contains(w_apple));
    CHECK(tr.contains(w_orange));
    CHECK(tr.contains(w_banana));
    CHECK_FALSE(tr.contains(w_apples));
}

TEST_CASE("check starts_with") {
    Trie tr;

    string w1 = "computer";
    string w2 = "code";
    tr.insert(w1);
    tr.insert(w2);

    string p_c = "c";
    string p_co = "co";
    string p_com = "com";
    string p_comp = "computer";
    string p_coder = "coder";
    string p_other = "data";

    CHECK(tr.starts_with(p_c));
    CHECK(tr.starts_with(p_co));
    CHECK(tr.starts_with(p_com));
    CHECK(tr.starts_with(p_comp));
    CHECK_FALSE(tr.starts_with(p_coder));
    CHECK_FALSE(tr.starts_with(p_other));
}

TEST_CASE("check sort_words") {
    Trie tr;

    string s1 = "zebra";
    string s2 = "cat";
    string s3 = "car";
    string s4 = "apple";
    string s5 = "app";

    tr.insert(s1);
    tr.insert(s2);
    tr.insert(s3);
    tr.insert(s4);
    tr.insert(s5);

    vector<string> sorted = tr.sort_words();
    REQUIRE_EQ(sorted.size(), 5);
    CHECK_EQ(sorted, vector<string>{"app", "apple", "car", "cat", "zebra"});
    CHECK_LT(sorted[0], sorted[1]);

    tr.insert(s2);
    tr.insert(s2);
    tr.insert(s5);

    vector<string> sorted_dubs = tr.sort_words();
    REQUIRE_EQ((int)sorted_dubs.size(), 8);
    CHECK_NE((int)sorted_dubs.size(), (int)sorted.size());
    CHECK_EQ(sorted_dubs, vector<string>{"app", "app", "apple", "car", "cat", "cat", "cat", "zebra"});
}
