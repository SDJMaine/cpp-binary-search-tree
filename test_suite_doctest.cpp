/* *************************************************
*  Name: Shayene Johnson
*  Assignment: 5
*  Purpose: Main program for testing a
*           BST class implemented in
*           binarysearchtree.cpp/.h files
************************************************* */

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include "doctest_test_helpers.h"

// VALUE_ONE Single-type test (int,string)
TEST_CASE("BST<int,string> getCount tests") {
    BinarySearchTree<int,std::string> bst;
    std::set<int> expected;
    std::vector<int> key = keys<int>();

    INFO("BST<int,string> getCount tests");

    SUBCASE("add increase count") {
        INFO("subcase: add count");
        test_insert_and_check(bst, expected, key[KEY_ONE], std::string("v1"));
        test_insert_and_check(bst, expected, key[VALUE_ONE], std::string("v2"));
    }

    SUBCASE("duplicate add does not change count") {
        INFO("subcase: duplicate add count");
        test_insert_and_check(bst, expected, key[KEY_ONE], std::string("v1"));
        bst.addNode(key[KEY_ONE], "vNEW");
        CHECK(bst.getCount() == expected.size());
    }

    SUBCASE("remove existing and missing") {
        INFO("subcase: remove count");
        test_insert_and_check(bst, expected, key[KEY_ONE], std::string("v1"));
        CHECK(bst.removeNode(key[KEY_ONE]) == true);
        expected.erase(key[KEY_ONE]);
        CHECK(bst.getCount() == expected.size());
        CHECK(bst.removeNode(NOT_IN_TREE_VAL) == false);
        CHECK(bst.getCount() == expected.size());
    }

    SUBCASE("clear empties the tree") {
        INFO("subcase: clear tree count");
        test_insert_and_check(bst, expected, key[KEY_ONE], std::string("v1"));
        test_insert_and_check(bst, expected, key[VALUE_ONE], std::string("v2"));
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

    SUBCASE("add increases count") {
        INFO("subcase: add count");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        test_insert_and_check(bst, expected, keysVec[KEY_TWO], val<Value>(VALUE_TWO));
    }

    SUBCASE("duplicate add does not change count") {
        INFO("subcase: duplicate add count");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        bst.addNode(keysVec[KEY_ONE], val<Value>(DUPLICATE_NEW_VAL));  // duplicate key
        CHECK(bst.getCount() == expected.size());
    }

    SUBCASE("remove existing and missing") {
        INFO("subcase: remove count");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        CHECK(bst.removeNode(keysVec[KEY_ONE]) == true);
        expected.erase(keysVec[KEY_ONE]);
        CHECK(bst.getCount() == expected.size());

        CHECK(bst.removeNode(missing_key<Key>()) == false);
        CHECK(bst.getCount() == expected.size());
    }

    SUBCASE("clear empties the tree") {
        INFO("subcase: clear tree count");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        test_insert_and_check(bst, expected, keysVec[KEY_TWO], val<Value>(VALUE_TWO));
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
        CHECK_FALSE(bst.contains(keys<Key>()[KEY_ONE]));
        CHECK_FALSE(bst.contains(missing_key<Key>()));
    }

    SUBCASE("single insert makes key detectable") {
        INFO("subcase: single insert");
        std::vector<Key> keysVec = keys<Key>();
        bst.addNode(keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        CHECK(bst.contains(keysVec[KEY_ONE]));           // now found
        CHECK_FALSE(bst.contains(missing_key<Key>())); // missing key still false
    }

    SUBCASE("multiple inserts add multiple detectable keys") {
        INFO("subcase: multiple inserts");
        std::vector<Key> keysVec = keys<Key>();
        bst.addNode(keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        bst.addNode(keysVec[KEY_TWO], val<Value>(VALUE_TWO));
        bst.addNode(keysVec[KEY_THREE], val<Value>(VALUE_THREE));
        CHECK(bst.contains(keysVec[KEY_ONE]));
        CHECK(bst.contains(keysVec[KEY_TWO]));
        CHECK(bst.contains(keysVec[KEY_THREE]));
        CHECK_FALSE(bst.contains(missing_key<Key>()));
    }

    SUBCASE("removeNode updates contains correctly") {
        INFO("subcase: removeNode");
        std::vector<Key> keysVec = keys<Key>();
        bst.addNode(keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        bst.addNode(keysVec[KEY_TWO], val<Value>(VALUE_TWO));
        bst.addNode(keysVec[KEY_THREE], val<Value>(VALUE_THREE));
        bst.removeNode(keysVec[KEY_TWO]);
        CHECK_FALSE(bst.contains(keysVec[KEY_TWO]));
        CHECK(bst.contains(keysVec[KEY_ONE]));
        CHECK(bst.contains(keysVec[KEY_THREE]));
    }

    SUBCASE("clear resets all keys") {
        INFO("subcase: clear tree");
        std::vector<Key> keysVec = keys<Key>();
        bst.addNode(keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        bst.addNode(keysVec[KEY_TWO], val<Value>(VALUE_TWO));
        bst.addNode(keysVec[KEY_THREE], val<Value>(VALUE_THREE));
        bst.clear();
        CHECK_FALSE(bst.contains(keysVec[KEY_ONE]));
        CHECK_FALSE(bst.contains(keysVec[KEY_TWO]));
        CHECK_FALSE(bst.contains(keysVec[KEY_THREE]));
    }
}

TEST_CASE("BST<int,string> getNode tests") {
    BinarySearchTree<int, std::string> bst;
    std::set<int> expected;
    std::vector<int> keysVec = keys<int>();
    std::string out;

    INFO("BST<int,string> getNode tests");

    SUBCASE("getNode returns false on empty tree") {
        INFO("subcase: empty tree");
        CHECK_FALSE(bst.getNode(keysVec[KEY_ONE], out));
    }

    SUBCASE("getNode retrieves correct value for single key") {
        INFO("subcase: single insert");
        bst.addNode(keysVec[KEY_ONE], val<std::string>(VALUE_ONE));
        CHECK(bst.getNode(keysVec[KEY_ONE], out));
        CHECK(out == val<std::string>(VALUE_ONE));
    }

    SUBCASE("getNode returns false for missing key") {
        INFO("subcase: missing key");
        bst.addNode(keysVec[KEY_ONE], val<std::string>(VALUE_ONE));
        CHECK_FALSE(bst.getNode(missing_key<int>(), out));
    }

    SUBCASE("getNode retrieves correct values for multiple keys") {
        INFO("subcase: multiple keys");
        bst.addNode(keysVec[KEY_ONE], val<std::string>(VALUE_ONE));
        bst.addNode(keysVec[KEY_TWO], val<std::string>(VALUE_TWO));
        bst.addNode(keysVec[KEY_THREE], val<std::string>(VALUE_THREE));

        CHECK(bst.getNode(keysVec[KEY_ONE], out));
        CHECK(out == val<std::string>(VALUE_ONE));

        CHECK(bst.getNode(keysVec[KEY_TWO], out));
        CHECK(out == val<std::string>(VALUE_TWO));

        CHECK(bst.getNode(keysVec[KEY_THREE], out));
        CHECK(out == val<std::string>(VALUE_THREE));
    }

    SUBCASE("getNode updates out parameter correctly after multiple calls") {
        INFO("subcase: sequential retrievals");
        bst.addNode(keysVec[KEY_ONE], val<std::string>(VALUE_ONE));
        bst.addNode(keysVec[KEY_TWO], val<std::string>(VALUE_TWO));

        CHECK(bst.getNode(keysVec[KEY_ONE], out));
        CHECK(out == val<std::string>(VALUE_ONE));

        CHECK(bst.getNode(keysVec[KEY_TWO], out));
        CHECK(out == val<std::string>(VALUE_TWO));
    }

    SUBCASE("getNode returns latest value after duplicate insert") {
        INFO("subcase: duplicate insert updates value");
        bst.addNode(keysVec[KEY_ONE], val<std::string>(VALUE_ONE));
        bst.addNode(keysVec[KEY_ONE], val<std::string>(VALUE_TWO)); // duplicate insert

        CHECK(bst.getNode(keysVec[KEY_ONE], out));
        CHECK(out == val<std::string>(VALUE_TWO)); // value should update
    }
}

TEST_CASE_TEMPLATE(
    "BST TEMPLATE getNode tests",
    Pair,
    std::pair<int, std::string>,
    std::pair<char, int>,
    std::pair<float, std::string>,
    std::pair<std::string, std::string>
) {
    using Key   = typename Pair::first_type;
    using Value = typename Pair::second_type;

    BinarySearchTree<Key, Value> bst;
    std::set<Key> expected;
    std::vector<Key> keysVec = keys<Key>();
    Value out;

    INFO("BST TEMPLATE getNode tests");

    SUBCASE("getNode returns false on empty tree") {
        INFO("subcase: empty tree");
        CHECK_FALSE(bst.getNode(keysVec[KEY_ONE], out));
    }

    SUBCASE("getNode retrieves correct value for single key") {
        INFO("subcase: single insert");
        bst.addNode(keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        CHECK(bst.getNode(keysVec[KEY_ONE], out));
        CHECK(out == val<Value>(VALUE_ONE));
    }

    SUBCASE("getNode returns false for missing key") {
        INFO("subcase: missing key");
        bst.addNode(keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        CHECK_FALSE(bst.getNode(missing_key<Key>(), out));
    }

    SUBCASE("getNode retrieves correct values for multiple keys") {
        INFO("subcase: multiple keys");
        bst.addNode(keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        bst.addNode(keysVec[KEY_TWO], val<Value>(VALUE_TWO));
        bst.addNode(keysVec[KEY_THREE], val<Value>(VALUE_THREE));

        CHECK(bst.getNode(keysVec[KEY_ONE], out));
        CHECK(out == val<Value>(VALUE_ONE));

        CHECK(bst.getNode(keysVec[KEY_TWO], out));
        CHECK(out == val<Value>(VALUE_TWO));

        CHECK(bst.getNode(keysVec[KEY_THREE], out));
        CHECK(out == val<Value>(VALUE_THREE));
    }

    SUBCASE("getNode updates out parameter correctly after multiple calls") {
        INFO("subcase: sequential retrievals");
        bst.addNode(keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        bst.addNode(keysVec[KEY_TWO], val<Value>(VALUE_TWO));

        CHECK(bst.getNode(keysVec[KEY_ONE], out));
        CHECK(out == val<Value>(VALUE_ONE));

        CHECK(bst.getNode(keysVec[KEY_TWO], out));
        CHECK(out == val<Value>(VALUE_TWO));
    }

    SUBCASE("getNode returns latest value after duplicate insert") {
        INFO("subcase: duplicate insert updates value");
        bst.addNode(keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        bst.addNode(keysVec[KEY_ONE], val<Value>(VALUE_TWO)); // duplicate insert

        CHECK(bst.getNode(keysVec[KEY_ONE], out));
        CHECK(out == val<Value>(VALUE_TWO)); // value should update
    }
}

TEST_CASE("BST<int,string> removeNode test") {
    BinarySearchTree<int, std::string> bst;
    std::set<int> expected;
    std::vector<int> keysVec = keys<int>();

    INFO("BST<int,string> removeNode tests");

    SUBCASE("returns false on empty tree") {
        INFO("subcase: empty tree remove");
        CHECK_FALSE(bst.removeNode(keysVec[KEY_ONE]));
    }

    SUBCASE("removing a leaf returns true and updates state") {
        INFO("subcase: remove leaf");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE],  val<std::string>(VALUE_ONE));   // root
        test_insert_and_check(bst, expected, keysVec[KEY_TWO],  val<std::string>(VALUE_TWO));   // left
        test_insert_and_check(bst, expected, keysVec[KEY_THREE],val<std::string>(VALUE_THREE)); // leaf under left

        CHECK(bst.removeNode(keysVec[KEY_THREE]) == true);
        expected.erase(keysVec[KEY_THREE]);
        CHECK(bst.getCount() == expected.size());
        CHECK_FALSE(bst.contains(keysVec[KEY_THREE]));
        CHECK(bst.contains(keysVec[KEY_ONE]));
        CHECK(bst.contains(keysVec[KEY_TWO]));
    }

     SUBCASE("removing a node with one child promotes that child") {
        INFO("subcase: remove one-child node");
        test_insert_and_check(bst, expected, keysVec[KEY_TWO],  val<std::string>(VALUE_ONE));   // root
        test_insert_and_check(bst, expected, keysVec[KEY_THREE],val<std::string>(VALUE_TWO));   // right child

        CHECK(bst.removeNode(keysVec[KEY_TWO]) == true);          // remove node w/ one child
        expected.erase(keysVec[KEY_TWO]);
        CHECK(bst.getCount() == expected.size());
        CHECK_FALSE(bst.contains(keysVec[KEY_TWO]));
        CHECK(bst.contains(keysVec[KEY_THREE]));
    }

    SUBCASE("removing a node with two children that is the root") {
        INFO("subcase: remove two-children root");
        test_insert_and_check(bst, expected, keysVec[KEY_THREE],val<std::string>(VALUE_ONE));   // root
        test_insert_and_check(bst, expected, keysVec[KEY_TWO],  val<std::string>(VALUE_TWO));   // left
        test_insert_and_check(bst, expected, keysVec[KEY_ONE],  val<std::string>(VALUE_THREE)); // right

        CHECK(bst.removeNode(keysVec[KEY_THREE]) == true);        // remove root (two children)
        expected.erase(keysVec[KEY_THREE]);
        CHECK(bst.getCount() == expected.size());
        CHECK_FALSE(bst.contains(keysVec[KEY_THREE]));
        CHECK(bst.contains(keysVec[KEY_TWO]));
        CHECK(bst.contains(keysVec[KEY_ONE]));
    }

    SUBCASE("removing a node with two children that is NOT the root") {
        INFO("subcase: remove internal two-children node");
        // Build tree where middle node (e.g., 6) has both left and right children
        test_insert_and_check(bst, expected, NODE_HIGH_TEST_VAL,  val<std::string>(VALUE_ONE));   // root
        test_insert_and_check(bst, expected, NODE_HEAD_TEST_VAL,  val<std::string>(VALUE_TWO));   // left child of root
        test_insert_and_check(bst, expected, VALUE_SIX,           val<std::string>(VALUE_THREE)); // right child of 5
        test_insert_and_check(bst, expected, VALUE_FOUR,          val<std::string>(VALUE_ONE));   // left child of 5

        CHECK(bst.removeNode(NODE_HEAD_TEST_VAL) == true);          // 5 has two children (4,6)
        expected.erase(NODE_HEAD_TEST_VAL);
        CHECK(bst.getCount() == expected.size());
        CHECK_FALSE(bst.contains(NODE_HEAD_TEST_VAL));
        CHECK(bst.contains(VALUE_FOUR));
        CHECK(bst.contains(VALUE_SIX));
        CHECK(bst.contains(NODE_HIGH_TEST_VAL));
    }

    SUBCASE("removing a missing key returns false and leaves count unchanged") {
        INFO("subcase: remove missing key");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<std::string>(VALUE_ONE));
        auto before = bst.getCount();
        CHECK_FALSE(bst.removeNode(missing_key<int>()));
        CHECK(bst.getCount() == before);
    }

    SUBCASE("removing the same key twice: first true, then false") {
        INFO("subcase: remove same key twice");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<std::string>(VALUE_ONE));
        CHECK(bst.removeNode(keysVec[KEY_ONE]) == true);
        expected.erase(keysVec[KEY_ONE]);
        CHECK(bst.getCount() == expected.size());

        CHECK(bst.removeNode(keysVec[KEY_ONE]) == false);         // already gone
        CHECK(bst.getCount() == expected.size());
    }

}

TEST_CASE_TEMPLATE(
    "BST removeNode behavior", Pair,
    std::pair<int, std::string>,
    std::pair<char, int>,
    std::pair<float, std::string>,
    std::pair<std::string, std::string>
) {
    using Key   = typename Pair::first_type;
    using Value = typename Pair::second_type;

    BinarySearchTree<Key, Value> bst;
    std::set<Key> expected;
    std::vector<Key> keysVec = keys<Key>();

    INFO("BST removeNode tests (templated)");

    SUBCASE("returns false on empty tree") {
        INFO("subcase: empty tree remove");
        CHECK_FALSE(bst.removeNode(keysVec[KEY_ONE]));
    }

    SUBCASE("removing a leaf returns true and updates state") {
        INFO("subcase: remove leaf");
        // Build a shape where the third inserted key is a leaf.
        test_insert_and_check(bst, expected, keysVec[KEY_ONE],  val<Value>(VALUE_ONE));    // root
        test_insert_and_check(bst, expected, keysVec[KEY_TWO],  val<Value>(VALUE_TWO));    // goes left or right
        test_insert_and_check(bst, expected, keysVec[KEY_THREE],val<Value>(VALUE_THREE));  // becomes a leaf under previous

        CHECK(bst.removeNode(keysVec[KEY_THREE]) == true);
        expected.erase(keysVec[KEY_THREE]);
        CHECK(bst.getCount() == expected.size());
        CHECK_FALSE(bst.contains(keysVec[KEY_THREE]));
        CHECK(bst.contains(keysVec[KEY_ONE]));
        CHECK(bst.contains(keysVec[KEY_TWO]));
    }

    SUBCASE("removing a node with one child promotes that child") {
        INFO("subcase: remove one-child node");
        // Create a parent with a single child by inserting two ordered keys.
        test_insert_and_check(bst, expected, keysVec[KEY_TWO],  val<Value>(VALUE_ONE));
        test_insert_and_check(bst, expected, keysVec[KEY_THREE],val<Value>(VALUE_TWO));    // becomes the single child

        CHECK(bst.removeNode(keysVec[KEY_TWO]) == true);
        expected.erase(keysVec[KEY_TWO]);
        CHECK(bst.getCount() == expected.size());
        CHECK_FALSE(bst.contains(keysVec[KEY_TWO]));
        CHECK(bst.contains(keysVec[KEY_THREE]));
    }

    SUBCASE("removing a node with two children that IS the root") {
        INFO("subcase: remove two-children root");
        // Arrange so root has both left and right children.
        test_insert_and_check(bst, expected, keysVec[KEY_THREE],val<Value>(VALUE_ONE));    // root
        test_insert_and_check(bst, expected, keysVec[KEY_TWO],  val<Value>(VALUE_TWO));    // one side
        test_insert_and_check(bst, expected, keysVec[KEY_ONE],  val<Value>(VALUE_THREE));  // other side

        CHECK(bst.removeNode(keysVec[KEY_THREE]) == true);   // remove root (two children)
        expected.erase(keysVec[KEY_THREE]);
        CHECK(bst.getCount() == expected.size());
        CHECK_FALSE(bst.contains(keysVec[KEY_THREE]));
        CHECK(bst.contains(keysVec[KEY_TWO]));
        CHECK(bst.contains(keysVec[KEY_ONE]));
    }

    SUBCASE("removing a node with two children that is NOT the root") {
        INFO("subcase: remove internal two-children node");
        // Use a fourth key to ensure the internal node gets two children.
        test_insert_and_check(bst, expected, keysVec[KEY_FOUR],        val<Value>(VALUE_ONE));     // root
        test_insert_and_check(bst, expected, keysVec[KEY_TWO],  val<Value>(VALUE_TWO));     // internal
        test_insert_and_check(bst, expected, keysVec[KEY_ONE],  val<Value>(VALUE_THREE));   // left child
        test_insert_and_check(bst, expected, keysVec[KEY_THREE],val<Value>(VALUE_ONE));     // right child

        CHECK(bst.removeNode(keysVec[KEY_TWO]) == true);      // remove internal with two children
        expected.erase(keysVec[KEY_TWO]);
        CHECK(bst.getCount() == expected.size());
        CHECK_FALSE(bst.contains(keysVec[KEY_TWO]));
        CHECK(bst.contains(keysVec[KEY_ONE]));
        CHECK(bst.contains(keysVec[KEY_THREE]));
        CHECK(bst.contains(keysVec[KEY_FOUR]));               // root still present
    }

    SUBCASE("removing a missing key returns false and leaves count unchanged") {
        INFO("subcase: remove missing key");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        auto before = bst.getCount();
        CHECK_FALSE(bst.removeNode(missing_key<Key>()));
        CHECK(bst.getCount() == before);
    }

    SUBCASE("removing the same key twice: first true, then false") {
        INFO("subcase: remove same key twice");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        CHECK(bst.removeNode(keysVec[KEY_ONE]) == true);
        expected.erase(keysVec[KEY_ONE]);
        CHECK(bst.getCount() == expected.size());

        CHECK(bst.removeNode(keysVec[KEY_ONE]) == false);     // already removed
        CHECK(bst.getCount() == expected.size());
    }
}

TEST_CASE("BST<int,string> clear() tests") {
    BinarySearchTree<int, std::string> bst;
    std::set<int> expected;
    std::vector<int> keysVec = keys<int>();

    INFO("BST<int,string> clear() tests");

    SUBCASE("clearing an empty tree leaves it unchanged") {
        INFO("subcase: clear on empty tree");
        CHECK(bst.isEmpty());
        bst.clear();
        CHECK(bst.isEmpty());
        CHECK(bst.getCount() == 0);
    }

    SUBCASE("clear removes all nodes and resets count") {
        INFO("subcase: clear populated tree");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE],   val<std::string>(VALUE_ONE));
        test_insert_and_check(bst, expected, keysVec[KEY_TWO],   val<std::string>(VALUE_TWO));
        test_insert_and_check(bst, expected, keysVec[KEY_THREE], val<std::string>(VALUE_THREE));

        CHECK_FALSE(bst.isEmpty());
        CHECK(bst.getCount() == expected.size());

        bst.clear();
        expected.clear();

        CHECK(bst.isEmpty());
        CHECK(bst.getCount() == 0);
        CHECK(expected.empty());
    }

    SUBCASE("clear followed by reuse works correctly") {
        INFO("subcase: clear then reuse");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<std::string>(VALUE_ONE));
        test_insert_and_check(bst, expected, keysVec[KEY_TWO], val<std::string>(VALUE_TWO));

        bst.clear();
        expected.clear();

        CHECK(bst.isEmpty());
        CHECK(bst.getCount() == 0);

        // Ensure BST can be reused after clearing
        test_insert_and_check(bst, expected, keysVec[KEY_THREE], val<std::string>(VALUE_THREE));
        CHECK_FALSE(bst.isEmpty());
        CHECK(bst.getCount() == expected.size());
        CHECK(bst.contains(keysVec[KEY_THREE]));
    }
}

TEST_CASE_TEMPLATE(
    "BST clear() behavior", Pair,
    std::pair<int, std::string>,
    std::pair<char, int>,
    std::pair<float, std::string>,
    std::pair<std::string, std::string>
) {
    using Key   = typename Pair::first_type;
    using Value = typename Pair::second_type;

    BinarySearchTree<Key, Value> bst;
    std::set<Key> expected;
    std::vector<Key> keysVec = keys<Key>();

    INFO("BST clear() tests (templated)");

    SUBCASE("clearing an empty tree leaves it unchanged") {
        INFO("subcase: clear on empty tree");
        CHECK(bst.isEmpty());
        bst.clear();
        CHECK(bst.isEmpty());
        CHECK(bst.getCount() == 0);
    }

    SUBCASE("clear removes all nodes and resets count") {
        INFO("subcase: clear populated tree");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE],   val<Value>(VALUE_ONE));
        test_insert_and_check(bst, expected, keysVec[KEY_TWO],   val<Value>(VALUE_TWO));
        test_insert_and_check(bst, expected, keysVec[KEY_THREE], val<Value>(VALUE_THREE));

        CHECK_FALSE(bst.isEmpty());
        CHECK(bst.getCount() == expected.size());

        bst.clear();
        expected.clear();

        CHECK(bst.isEmpty());
        CHECK(bst.getCount() == 0);
        CHECK(expected.empty());
    }

    SUBCASE("clear followed by reuse works correctly") {
        INFO("subcase: clear then reuse");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        test_insert_and_check(bst, expected, keysVec[KEY_TWO], val<Value>(VALUE_TWO));

        bst.clear();
        expected.clear();

        CHECK(bst.isEmpty());
        CHECK(bst.getCount() == 0);

        // Ensure BST accepts new inserts after clear
        test_insert_and_check(bst, expected, keysVec[KEY_THREE], val<Value>(VALUE_THREE));
        CHECK_FALSE(bst.isEmpty());
        CHECK(bst.getCount() == expected.size());
        CHECK(bst.contains(keysVec[KEY_THREE]));
    }
}

TEST_CASE_TEMPLATE(
    "BST isEmpty() behavior",
    Pair,
    std::pair<int, std::string>,
    std::pair<char, int>,
    std::pair<float, std::string>,
    std::pair<std::string, std::string>
) {
    using Key   = typename Pair::first_type;
    using Value = typename Pair::second_type;

    BinarySearchTree<Key, Value> bst;
    std::set<Key> expected;
    std::vector<Key> keysVec = keys<Key>();

    INFO("BST isEmpty() tests (templated)");

    SUBCASE("newly created tree is empty") {
        INFO("subcase: empty on construction");
        CHECK(bst.isEmpty());
        CHECK(bst.getCount() == 0);
    }

    SUBCASE("tree is not empty after insertion") {
        INFO("subcase: non-empty after insert");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        CHECK_FALSE(bst.isEmpty());
        CHECK(bst.getCount() == expected.size());
    }

    SUBCASE("tree becomes empty after clear") {
        INFO("subcase: empty after clear");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        test_insert_and_check(bst, expected, keysVec[KEY_TWO], val<Value>(VALUE_TWO));

        CHECK_FALSE(bst.isEmpty());
        bst.clear();
        expected.clear();

        CHECK(bst.isEmpty());
        CHECK(bst.getCount() == 0);
    }

    SUBCASE("tree becomes empty after removing all nodes") {
        INFO("subcase: empty after removing all nodes");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        test_insert_and_check(bst, expected, keysVec[KEY_TWO], val<Value>(VALUE_TWO));

        CHECK_FALSE(bst.isEmpty());
        bst.removeNode(keysVec[KEY_ONE]);
        bst.removeNode(keysVec[KEY_TWO]);
        expected.clear();

        CHECK(bst.isEmpty());
        CHECK(bst.getCount() == 0);
    }
}

TEST_CASE_TEMPLATE(
    "BST getRootData() tests", Pair,
    std::pair<int, std::string>,
    std::pair<char, int>,
    std::pair<float, std::string>,
    std::pair<std::string, std::string>
) {
    using Key   = typename Pair::first_type;
    using Value = typename Pair::second_type;

    BinarySearchTree<Key, Value> bst;
    std::set<Key> expected;
    std::vector<Key> keysVec = keys<Key>();
    Key rootKey{};
    Value rootValue{};

    INFO("BST getRootData() tests (templated)");

    SUBCASE("getRootData returns false on empty tree") {
        INFO("subcase: empty tree");
        CHECK_FALSE(bst.getRootData(rootKey, rootValue));
    }

    SUBCASE("getRootData retrieves correct key and value after single insert") {
        INFO("subcase: single insert");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));

        CHECK(bst.getRootData(rootKey, rootValue));
        CHECK(rootKey == keysVec[KEY_ONE]);
        CHECK(rootValue == val<Value>(VALUE_ONE));
    }

    SUBCASE("getRootData reflects first inserted key as root") {
        INFO("subcase: first inserted key remains root");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        test_insert_and_check(bst, expected, keysVec[KEY_TWO], val<Value>(VALUE_TWO));

        CHECK(bst.getRootData(rootKey, rootValue));
        CHECK(rootKey == keysVec[KEY_ONE]);   // first inserted key = root
        CHECK(rootValue == val<Value>(VALUE_ONE));
    }

    SUBCASE("getRootData updates root correctly after clear and reinsertion") {
        INFO("subcase: clear and reinsertion");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        bst.clear();
        expected.clear();
        CHECK_FALSE(bst.getRootData(rootKey, rootValue));

        test_insert_and_check(bst, expected, keysVec[KEY_TWO], val<Value>(VALUE_TWO));
        CHECK(bst.getRootData(rootKey, rootValue));
        CHECK(rootKey == keysVec[KEY_TWO]);
        CHECK(rootValue == val<Value>(VALUE_TWO));
    }
}

TEST_CASE_TEMPLATE(
    "BST addNode tests", Pair,
    std::pair<int, std::string>,
    std::pair<char, int>,
    std::pair<float, std::string>,
    std::pair<std::string, std::string>
) {
    using Key   = typename Pair::first_type;
    using Value = typename Pair::second_type;

    BinarySearchTree<Key, Value> bst;
    std::set<Key> expected;
    std::vector<Key> keysVec = keys<Key>();
    Value out;

    INFO("BST addNode (templated) tests");

    SUBCASE("first-time insert increases count") {
        INFO("subcase: basic insert");
        test_insert_expect_count_and_contains(bst, expected, keysVec[KEY_ONE],   val<Value>(VALUE_ONE));
        CHECK(bst.getNode(keysVec[KEY_ONE], out));
        CHECK(out == val<Value>(VALUE_ONE));
    }

    SUBCASE("inserting multiple distinct keys grows count appropriately") {
        INFO("subcase: multiple distinct inserts");
        test_insert_expect_count_and_contains(bst, expected, keysVec[KEY_ONE],   val<Value>(VALUE_ONE));
        test_insert_expect_count_and_contains(bst, expected, keysVec[KEY_TWO],   val<Value>(VALUE_TWO));
        test_insert_expect_count_and_contains(bst, expected, keysVec[KEY_THREE], val<Value>(VALUE_THREE));
        CHECK(bst.getCount() == expected.size());
        CHECK(bst.contains(keysVec[KEY_ONE]));
        CHECK(bst.contains(keysVec[KEY_TWO]));
        CHECK(bst.contains(keysVec[KEY_THREE]));
    }

    SUBCASE("duplicate insert does not change count and updates value") {
        INFO("subcase: duplicate key overwrite");
        test_insert_expect_count_and_contains(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));

        int before = bst.getCount();
        bst.addNode(keysVec[KEY_ONE], val<Value>(VALUE_TWO));   // duplicate

        CHECK(bst.getCount() == before);
        CHECK(bst.getNode(keysVec[KEY_ONE], out));
        CHECK(out == val<Value>(VALUE_TWO));
    }
}

TEST_CASE_TEMPLATE(
    "BST getHeight() tests", Pair,
    std::pair<int, std::string>,
    std::pair<char, int>,
    std::pair<float, std::string>,
    std::pair<std::string, std::string>
) {
    using Key   = typename Pair::first_type;
    using Value = typename Pair::second_type;

    BinarySearchTree<Key, Value> bst;
    std::set<Key> expected;
    std::vector<Key> keysVec = keys<Key>();

    INFO("BST getHeight() tests (templated)");

    SUBCASE("empty tree has height 0") {
        INFO("subcase: empty height");
        CHECK(bst.getHeight() == 0);
    }

    SUBCASE("single insert gives height at least 1") {
        INFO("subcase: one node height");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        CHECK(bst.getHeight() >= VALUE_ONE);
        CHECK(bst.getHeight() <= bst.getCount());
    }

    SUBCASE("height is non-decreasing with inserts") {
        INFO("subcase: height non-decrease on inserts");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        int h1 = bst.getHeight();
        CHECK(h1 >= VALUE_ONE);
        CHECK(h1 <= bst.getCount());

        test_insert_and_check(bst, expected, keysVec[KEY_TWO], val<Value>(VALUE_TWO));
        int h2 = bst.getHeight();
        CHECK(h2 >= h1);
        CHECK(h2 <= bst.getCount());

        test_insert_and_check(bst, expected, keysVec[KEY_THREE], val<Value>(VALUE_THREE));
        int h3 = bst.getHeight();
        CHECK(h3 >= h2);
        CHECK(h3 <= bst.getCount());
    }

    SUBCASE("height adheres to basic bounds after removals") {
        INFO("subcase: removals keep height within bounds");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE],   val<Value>(VALUE_ONE));
        test_insert_and_check(bst, expected, keysVec[KEY_TWO],   val<Value>(VALUE_TWO));
        test_insert_and_check(bst, expected, keysVec[KEY_THREE], val<Value>(VALUE_THREE));

        int h_before = bst.getHeight();
        CHECK(h_before >= VALUE_ONE);
        CHECK(h_before <= bst.getCount());

        bst.removeNode(keysVec[KEY_TWO]);
        expected.erase(keysVec[KEY_TWO]);

        int h_after = bst.getHeight();
        CHECK(h_after >= 0);
        CHECK(h_after <= bst.getCount());
        // Height should not exceed previous height after a removal
        CHECK(h_after <= h_before);
    }

    SUBCASE("clear resets height to 0") {
        INFO("subcase: height after clear");
        test_insert_and_check(bst, expected, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        test_insert_and_check(bst, expected, keysVec[KEY_TWO], val<Value>(VALUE_TWO));
        CHECK(bst.getHeight() >= VALUE_ONE);

        bst.clear();
        expected.clear();

        CHECK(bst.getHeight() == 0);
        CHECK(bst.getCount() == 0);
    }
}

TEST_CASE("BST<int,string> getHeight() additional shapes") {
    BinarySearchTree<int, std::string> bst;
    std::set<int> expected;
    std::vector<int> keysVec = keys<int>();

    INFO("BST<int,string> getHeight() tests");

    SUBCASE("empty tree has height 0") {
        INFO("subcase: empty height");
        CHECK(bst.getHeight() == 0);
    }

    SUBCASE("single insert gives height 1") {
        INFO("subcase: one node height");
        test_insert_and_check(bst, expected, NODE_HEAD_TEST_VAL, val<std::string>(VALUE_ONE));
        CHECK(bst.getHeight() == VALUE_ONE);
    }

    SUBCASE("right-skewed chain (increasing order)") {
        INFO("subcase: right-skewed chain");
        std::vector<int> ordered = {VALUE_ONE, VALUE_TWO, VALUE_THREE};
        int i;
        int ordered_size = ordered.size();

        for (i = 0; i < ordered_size; ++i)
            test_insert_and_check(bst, expected, ordered[i], val<std::string>(i + 1));

        // Each node added to the right increases height by 1
        CHECK(bst.getHeight() == bst.getCount());
    }

    SUBCASE("left-skewed chain (decreasing order)") {
        INFO("subcase: left-skewed chain");
        std::vector<int> ordered = {VALUE_THREE, VALUE_TWO, VALUE_ONE};
        int i;
        int ordered_size = ordered.size();

        for (i = 0; i < ordered_size; ++i)
            test_insert_and_check(bst, expected, ordered[i], val<std::string>(i + 1));

        // Each node added to the left increases height by 1
        CHECK(bst.getHeight() == bst.getCount());
    }

    SUBCASE("balanced 3-node tree (manual median order)") {
        INFO("subcase: balanced shape");
        // Insert median first, then left and right
        std::vector<int> ordered = {VALUE_TWO, VALUE_ONE, VALUE_THREE};
        int i;
        int ordered_size = ordered.size();

        for (i = 0; i < ordered_size; ++i)
            test_insert_and_check(bst, expected, ordered[i], val<std::string>(i + 1));

        // Perfectly balanced 3-node tree has height = 2 (nodes-based)
        CHECK(bst.getHeight() == VALUE_TWO);
    }

    SUBCASE("height returns to 0 after clear") {
        INFO("subcase: reset height after clear");
        test_insert_and_check(bst, expected, VALUE_ONE, val<std::string>(VALUE_ONE));
        test_insert_and_check(bst, expected, VALUE_TWO, val<std::string>(VALUE_TWO));
        CHECK(bst.getHeight() > 0);

        bst.clear();
        expected.clear();

        CHECK(bst.getHeight() == 0);
        CHECK(bst.getCount() == 0);
    }
}


TEST_CASE_TEMPLATE(
    "BST constructor tests", Pair,
    std::pair<int, std::string>,
    std::pair<char, int>,
    std::pair<float, std::string>,
    std::pair<std::string, std::string>
) {
    using Key   = typename Pair::first_type;
    using Value = typename Pair::second_type;

    INFO("BST constructor tests (templated)");

    SUBCASE("default constructor creates empty tree") {
        INFO("subcase: default constructor");
        BinarySearchTree<Key, Value> bst;
        CHECK(bst.isEmpty());
        CHECK(bst.getCount() == 0);
        CHECK(bst.getHeight() == 0);

        Key rootKey{};
        Value rootValue{};
        CHECK_FALSE(bst.getRootData(rootKey, rootValue));
    }
}

TEST_CASE_TEMPLATE(
    "BST safety and edge-case behavior",
    Pair,
    std::pair<int, std::string>,
    std::pair<char, int>,
    std::pair<float, std::string>,
    std::pair<std::string, std::string>
) {
    using Key   = typename Pair::first_type;
    using Value = typename Pair::second_type;

    INFO("BST safety and edge-case tests (templated)");

    SUBCASE("getNode does not modify out parameter on miss") {
        INFO("subcase: getNode preserves out");
        BinarySearchTree<Key,Value> bst;
        auto out = val<Value>(VALUE_ONE);
        CHECK_FALSE(bst.getNode(missing_key<Key>(), out));
        CHECK(out == val<Value>(VALUE_ONE));
    }

    SUBCASE("contains and getNode do not change count") {
        INFO("subcase: side-effect-free queries");
        BinarySearchTree<Key,Value> bst;
        std::vector<Key> keysVec = keys<Key>();

        test_simple_insert(bst, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        int before = bst.getCount();

        Value out;
        CHECK(bst.contains(keysVec[KEY_ONE]));
        CHECK_FALSE(bst.contains(missing_key<Key>()));
        CHECK(bst.getNode(keysVec[KEY_ONE], out));
        CHECK_FALSE(bst.getNode(missing_key<Key>(), out));
        CHECK(bst.getCount() == before);
    }

    SUBCASE("clear is idempotent") {
        INFO("subcase: clear() can be called repeatedly");
        BinarySearchTree<Key,Value> bst;
        std::vector<Key> keysVec = keys<Key>();
        test_simple_insert(bst, keysVec[KEY_ONE], val<Value>(VALUE_ONE));

        bst.clear();
        CHECK(bst.getCount() == 0);
        bst.clear(); // call again
        CHECK(bst.getCount() == 0);
        CHECK(bst.isEmpty());
    }

    SUBCASE("duplicate add overwrites value without increasing count") {
        INFO("subcase: duplicate add overwrites");
        BinarySearchTree<Key,Value> bst;
        std::vector<Key> keysVec = keys<Key>();
        test_simple_insert(bst, keysVec[KEY_ONE], val<Value>(VALUE_ONE));
        test_simple_insert(bst, keysVec[KEY_ONE], val<Value>(VALUE_TWO));  // duplicate key

        Value out;
        CHECK(bst.getNode(keysVec[KEY_ONE], out));
        CHECK(out == val<Value>(VALUE_TWO));
        CHECK(bst.getCount() == VALUE_ONE);
    }

    SUBCASE("getRootData leaves outputs unchanged on empty tree") {
        INFO("subcase: getRootData preserves outputs when false");
        BinarySearchTree<Key,Value> bst;
        Key   rk = Key{};
        Value rv = val<Value>(VALUE_ONE);
        CHECK_FALSE(bst.getRootData(rk, rv));
        CHECK(rv == val<Value>(VALUE_ONE));
    }
}