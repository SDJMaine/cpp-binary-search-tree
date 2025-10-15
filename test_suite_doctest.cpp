#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include "doctest_test_helpers.h"

// 1) Single-type test (int,string)
TEST_CASE("BST<int,string> getCount") {
    BinarySearchTree<int,std::string> bst;
    std::set<int> expected;
    std::vector<int> key = keys<int>();

    auto insert = [&](int k, const std::string& v){
        bst.addNode(k, v);
        expected.insert(k);
        CHECK(bst.getCount() == static_cast<int>(expected.size()));
    };

    SUBCASE("add increase count") {
        INFO("subcase: add count");
        insert(key[0], "v1");
        insert(key[1], "v2");
    }

    SUBCASE("duplicate add does not change count") {
        INFO("subcase: duplicate add count");
        insert(key[0], "v1");
        bst.addNode(key[0], "vNEW");
        CHECK(bst.getCount() == expected.size());
    }

    SUBCASE("remove existing and missing") {
        INFO("subcase: remove count");
        insert(key[0], "v1");
        CHECK(bst.removeNode(key[0]) == true);
        expected.erase(key[0]);
        CHECK(bst.getCount() == expected.size());
        CHECK(bst.removeNode(NOT_IN_TREE_VAL) == false);
        CHECK(bst.getCount() == expected.size());
    }

    SUBCASE("clear empties the tree") {
        INFO("subcase: clear tree count");
        insert(key[0], "v1");
        insert(key[1], "v2");
        bst.clear();
        expected.clear();
        CHECK(bst.getCount() == 0);
    }
}