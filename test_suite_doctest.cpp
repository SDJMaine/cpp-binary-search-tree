#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include "doctest_test_helpers.h"

// VALUE_ONE Single-type test (int,string)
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

TEST_CASE("BST<int,string> contains tests") {
    BinarySearchTree<int, std::string> bst;

    INFO("BST<int,string> contains test");

    // Empty tree should not contain anything
    CHECK_FALSE(bst.contains(NODE_HEAD_TEST_VAL));
    SUBCASE("empty tree contains nothing") {
        INFO("subcase: empty tree");
        CHECK_FALSE(bst.contains(NODE_HEAD_TEST_VAL));
        CHECK_FALSE(bst.contains(NOT_IN_TREE_VAL));
    }

    SUBCASE("single insert makes key detectable") {
        INFO("subcase: single insert");
        bst.addNode(NODE_HEAD_TEST_VAL, "v1");
        CHECK(bst.contains(NODE_HEAD_TEST_VAL));          // now found
        CHECK_FALSE(bst.contains(NOT_IN_TREE_VAL));   // missing key still false
    }

    SUBCASE("multiple inserts add multiple detectable keys") {
        INFO("subcase: multiple inserts");
        bst.addNode(VALUE_THREE, "v2");
        bst.addNode(NODE_HEAD_TEST_VAL, "v1");
        bst.addNode(NODE_HIGH_TEST_VAL, "v3");
        CHECK(bst.contains(VALUE_THREE));
        CHECK(bst.contains(NODE_HEAD_TEST_VAL));
        CHECK(bst.contains(NODE_HIGH_TEST_VAL));
        CHECK_FALSE(bst.contains(NOT_IN_TREE_VAL));
    }

    SUBCASE("removeNode updates contains correctly") {
        INFO("subcase: removeNode");
        bst.addNode(VALUE_THREE, "v2");
        bst.addNode(NODE_HEAD_TEST_VAL, "v1");
        bst.addNode(NODE_HIGH_TEST_VAL, "v3");
        bst.removeNode(VALUE_THREE);
        CHECK_FALSE(bst.contains(VALUE_THREE));
        CHECK(bst.contains(NODE_HEAD_TEST_VAL));
        CHECK(bst.contains(NODE_HIGH_TEST_VAL));
    }

    SUBCASE("clear resets all keys") {
        INFO("subcase: clear tree");
        bst.addNode(VALUE_THREE, "v2");
        bst.addNode(NODE_HEAD_TEST_VAL, "v1");
        bst.addNode(NODE_HIGH_TEST_VAL, "v3");
        bst.clear();
        CHECK_FALSE(bst.contains(VALUE_THREE));
        CHECK_FALSE(bst.contains(NODE_HEAD_TEST_VAL));
        CHECK_FALSE(bst.contains(NODE_HIGH_TEST_VAL));
    }
}

TEST_CASE_TEMPLATE(
    "BST TEMPLATE contains tests", Pair,
    std::pair<int, std::string>,
    std::pair<char, int>,
    std::pair<float, std::string>,
    std::pair<std::string, std::string> ) {
    
    using Key   = typename Pair::first_type;
    using Value = typename Pair::second_type;

    INFO("BST TEMPLATE contains test");

    BinarySearchTree<Key, Value> bst;

    SUBCASE("empty tree contains nothing") {
        INFO("subcase: empty tree");
        CHECK_FALSE(bst.contains(keys<Key>()[0]));
        CHECK_FALSE(bst.contains(missing_key<Key>()));
    }

    SUBCASE("single insert makes key detectable") {
        INFO("subcase: single insert");
        std::vector<Key> keysVec = keys<Key>();
        bst.addNode(keysVec[0], val<Value>(VALUE_ONE));
        CHECK(bst.contains(keysVec[0]));           // now found
        CHECK_FALSE(bst.contains(missing_key<Key>())); // missing key still false
    }

    SUBCASE("multiple inserts add multiple detectable keys") {
        INFO("subcase: multiple inserts");
        std::vector<Key> keysVec = keys<Key>();
        bst.addNode(keysVec[0], val<Value>(VALUE_ONE));
        bst.addNode(keysVec[VALUE_ONE], val<Value>(VALUE_TWO));
        bst.addNode(keysVec[VALUE_TWO], val<Value>(VALUE_THREE));
        CHECK(bst.contains(keysVec[0]));
        CHECK(bst.contains(keysVec[VALUE_ONE]));
        CHECK(bst.contains(keysVec[VALUE_TWO]));
        CHECK_FALSE(bst.contains(missing_key<Key>()));
    }

    SUBCASE("removeNode updates contains correctly") {
        INFO("subcase: removeNode");
        std::vector<Key> keysVec = keys<Key>();
        bst.addNode(keysVec[0], val<Value>(VALUE_ONE));
        bst.addNode(keysVec[VALUE_ONE], val<Value>(VALUE_TWO));
        bst.addNode(keysVec[VALUE_TWO], val<Value>(VALUE_THREE));
        bst.removeNode(keysVec[VALUE_ONE]);
        CHECK_FALSE(bst.contains(keysVec[VALUE_ONE]));
        CHECK(bst.contains(keysVec[0]));
        CHECK(bst.contains(keysVec[VALUE_TWO]));
    }

    SUBCASE("clear resets all keys") {
        INFO("subcase: clear tree");
        std::vector<Key> keysVec = keys<Key>();
        bst.addNode(keysVec[0], val<Value>(VALUE_ONE));
        bst.addNode(keysVec[VALUE_ONE], val<Value>(VALUE_TWO));
        bst.addNode(keysVec[VALUE_TWO], val<Value>(VALUE_THREE));
        bst.clear();
        CHECK_FALSE(bst.contains(keysVec[0]));
        CHECK_FALSE(bst.contains(keysVec[VALUE_ONE]));
        CHECK_FALSE(bst.contains(keysVec[VALUE_TWO]));
    }
}