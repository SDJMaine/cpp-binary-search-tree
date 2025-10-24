/* *************************************************
*  Name: Shayene Johnson
*  Assignment: 5
*  Purpose: Helper functions for
*           the test suite of a binary search tree
*           found in test_suite_doctest.cpp
************************************************* */

#include "test_suite_helper_functions.h"

template <>
std::vector<int> keys<int>() {
    /* **************************
     * Provides a predefined set
     * of integer keys used by
     * the test suite for repeatable
     * binary search tree scenarios.
     *
     * @param na : na
     * @exception na : na
     * @return std::vector<int> : values
     ****************************/
    return {
        NODE_HEAD_TEST_VAL,
        VALUE_THREE,
        VALUE_FOUR,
        NODE_HIGH_TEST_VAL,
        VALUE_SIX,
        VALUE_TWO
    };
}

template <>
int missing_key<int>() {
    /* **************************
     * Returns an integer key that
     * is guaranteed not to exist
     * in the predefined integer
     * dataset for negative tests.
     *
     * @param na : na
     * @exception na : na
     * @return int : NOT_IN_TREE_VAL
     ****************************/
    return NOT_IN_TREE_VAL;
}

template <>
std::vector<float> keys<float>() {
    /* **************************
     * Provides a predefined set
     * of floating point keys for
     * tests, mirroring the integer
     * dataset via safe casting.
     *
     * @param na : na
     * @exception na : na
     * @return std::vector<float> : values
     ****************************/
    return {
        static_cast<float>(NODE_HEAD_TEST_VAL),
        static_cast<float>(VALUE_THREE),
        static_cast<float>(VALUE_FOUR),
        static_cast<float>(NODE_HIGH_TEST_VAL),
        static_cast<float>(VALUE_SIX),
        static_cast<float>(VALUE_TWO)
    };
}

template <>
float missing_key<float>() {
    /* **************************
     * Returns a floating point key
     * that is guaranteed not to be
     * in the predefined float data,
     * for negative test scenarios.
     *
     * @param na : na
     * @exception na : na
     * @return float : static_cast<float>(NOT_IN_TREE_VAL)
     ****************************/
    return static_cast<float>(NOT_IN_TREE_VAL);
}

template <>
std::vector<char> keys<char>() {
    /* **************************
     * Provides a predefined set
     * of character keys used for
     * testing BST behavior with
     * character-based ordering.
     *
     * @param na : na
     * @exception na : na
     * @return std::vector<char> : values
     ****************************/
    return { CH_E, CH_C, CH_D, CH_H, CH_F, CH_B };
}

template <>
char missing_key<char>() {
    /* **************************
     * Returns a character key that
     * does not appear in the test
     * character dataset to support
     * negative path assertions.
     *
     * @param na : na
     * @exception na : na
     * @return char : CH_MISS
     ****************************/
    return CH_MISS;
}

template <>
std::vector<std::string> keys<std::string>() {
    /* **************************
     * Provides a predefined set
     * of string keys used by the
     * test suite to validate BST
     * behavior with strings.
     *
     * @param na : na
     * @exception na : na
     * @return std::vector<std::string> : values
     ****************************/
    return {
        std::string(STR_ALPHA),
        std::string(STR_CHARLIE),
        std::string(STR_DELTA),
        std::string(STR_HOTEL),
        std::string(STR_FOXTROT),
        std::string(STR_BRAVO)
    };
}

template <>
std::string missing_key<std::string>() {
    /* **************************
     * Returns a string key that
     * is not present in the test
     * string dataset for use in
     * negative test scenarios.
     *
     * @param na : na
     * @exception na : na
     * @return std::string : STR_MISSING
     ****************************/
    return {STR_MISSING};
}

template <>
std::string val<std::string>(int i) {
    /* **************************
     * Produces a deterministic
     * string value for tests by
     * prefixing the supplied int
     * with a fixed string token.
     *
     * @param int : i
     * @exception na : na
     * @return std::string : value
     ****************************/
    return std::string(STR_V_PREFIX) + std::to_string(i);
}

template <>
int val<int>(int i) {
    /* **************************
     * Identity mapping for int
     * test values that returns
     * the provided integer as is
     * for predictable behavior.
     *
     * @param int : i
     * @exception na : na
     * @return int : i
     ****************************/
    return i;
}

template <typename Key, typename Value>
void test_insert_and_check(BinarySearchTree<Key, Value>& bst, std::set<Key>& expected, const Key& k, const Value& v) {
    /* **************************
     * Inserts a key-value pair
     * into the binary search tree,
     * adds the key to the expected
     * set, and checks that the
     * node count matches the set.
     *
     * @param BinarySearchTree<Key,Value>& : bst
     * @param std::set<Key>& : expected
     * @param const Key& : k
     * @param const Value& : v
     * @exception na : na
     * @return void : validates count
     ****************************/
    bst.addNode(k, v);
    expected.insert(k);
    CHECK(bst.getCount() == expected.size());
}

template <typename Key, typename Value>
void test_insert_expect_count_and_contains(BinarySearchTree<Key, Value>& bst, std::set<Key>& expected, const Key& k, const Value& v) {
    /* **************************
     * Inserts a key-value pair
     * into the binary search tree,
     * adds the key to the expected
     * set, and verifies that the
     * node count and key presence
     * are both correct.
     *
     * @param BinarySearchTree<Key,Value>& : bst
     * @param std::set<Key>& : expected
     * @param const Key& : k
     * @param const Value& : v
     * @exception na : na
     * @return void : validates insert
     ****************************/
    bst.addNode(k, v);
    expected.insert(k);
    CHECK(bst.getCount() == expected.size());
    CHECK(bst.contains(k));
}

template <typename Key, typename Value>
void test_simple_insert(BinarySearchTree<Key, Value>& bst, const Key& k, const Value& v) {
    /* **************************
     * Inserts a single key-value
     * pair into the binary search
     * tree without performing any
     * additional validation checks.
     *
     * @param BinarySearchTree<Key,Value>& : bst
     * @param const Key& : k
     * @param const Value& : v
     * @exception na : na
     * @return void : inserts node
     ****************************/
    bst.addNode(k, v);
}

// Explicit template instantiation for allowed types
template void test_insert_and_check<int, std::string>(BinarySearchTree<int, std::string>&, std::set<int>&, const int&, const std::string&);
template void test_insert_and_check<char, int>(BinarySearchTree<char, int>&, std::set<char>&, const char&, const int&);
template void test_insert_and_check<float, std::string>(BinarySearchTree<float, std::string>&, std::set<float>&, const float&, const std::string&);
template void test_insert_and_check<std::string, std::string>(BinarySearchTree<std::string, std::string>&, std::set<std::string>&, const std::string&, const std::string&);
template void test_insert_expect_count_and_contains<int, std::string>(BinarySearchTree<int, std::string>&, std::set<int>&, const int&, const std::string&);
template void test_insert_expect_count_and_contains<char, int>(BinarySearchTree<char, int>&, std::set<char>&, const char&, const int&);
template void test_insert_expect_count_and_contains<float, std::string>(BinarySearchTree<float, std::string>&, std::set<float>&, const float&, const std::string&);
template void test_insert_expect_count_and_contains<std::string, std::string>(BinarySearchTree<std::string, std::string>&, std::set<std::string>&, const std::string&, const std::string&);
template void test_simple_insert<int, std::string>(BinarySearchTree<int, std::string>&, const int&, const std::string&);
template void test_simple_insert<char, int>(BinarySearchTree<char, int>&, const char&, const int&);
template void test_simple_insert<float, std::string>(BinarySearchTree<float, std::string>&, const float&, const std::string&);
template void test_simple_insert<std::string, std::string>(BinarySearchTree<std::string, std::string>&, const std::string&, const std::string&);