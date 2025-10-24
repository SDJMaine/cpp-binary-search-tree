#include "test_suite_helper_functions.h"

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