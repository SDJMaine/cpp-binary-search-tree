#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include "doctest_test_helpers.h"

// 1) Single-type test (int,string)
TEST_CASE("BST<int,string> getCount tests") {
    BinarySearchTree<int,std::string> bst;
    std::set<int> expected;
    std::vector<int> key = keys<int>();

    INFO("BST<int,string> getCount tests");

    auto insert = [&](int k, const std::string& v){
        bst.addNode(k, v);
        expected.insert(k);
        CHECK(bst.getCount() == expected.size());
    };

    SUBCASE("add increase count") {
        INFO("subcase: add count");
        insert(key[0], "v1");
        insert(key[VALUE_ONE], "v2");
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
        insert(key[VALUE_ONE], "v2");
        bst.clear();
        expected.clear();
        CHECK(bst.getCount() == 0);
    }
}

TEST_CASE_TEMPLATE(
    "BST TEMPLATE getCount tests", Pair,
    std::pair<int, std::string>,
    std::pair<char, int>,
    std::pair<float, std::string>,
    std::pair<std::string, std::string>) {

    using Key   = typename Pair::first_type;
    using Value = typename Pair::second_type;

    INFO("BST Template getCount Tests");

    BinarySearchTree<Key, Value> bst;
    std::set<Key> expected;
    std::vector<Key> keysVec = keys<Key>();

    auto insert = [&](Key k, const Value& v){
        bst.addNode(k, v);
        expected.insert(k);
        CHECK(bst.getCount() == expected.size());
    };

    SUBCASE("add increases count") {
        INFO("subcase: add count");
        insert(keysVec[0], val<Value>(VALUE_ONE));
        insert(keysVec[VALUE_ONE], val<Value>(VALUE_TWO));
    }

    SUBCASE("duplicate add does not change count") {
        INFO("subcase: duplicate add count");
        insert(keysVec[0], val<Value>(VALUE_ONE));
        bst.addNode(keysVec[0], val<Value>(DUPLICATE_NEW_VAL));  // duplicate key
        CHECK(bst.getCount() == expected.size());
    }

    SUBCASE("remove existing and missing") {
        INFO("subcase: remove count");
        insert(keysVec[0], val<Value>(VALUE_ONE));
        CHECK(bst.removeNode(keysVec[0]) == true);
        expected.erase(keysVec[0]);
        CHECK(bst.getCount() == expected.size());

        CHECK(bst.removeNode(missing_key<Key>()) == false);
        CHECK(bst.getCount() == expected.size());
    }

    SUBCASE("clear empties the tree") {
        INFO("subcase: clear tree count");
        insert(keysVec[0], val<Value>(VALUE_ONE));
        insert(keysVec[VALUE_ONE], val<Value>(VALUE_TWO));
        bst.clear();
        expected.clear();
        CHECK(bst.getCount() == 0);
    }

}