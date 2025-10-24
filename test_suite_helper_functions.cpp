#include "test_suite_helper_functions.h"
#include "doctest.h" // for CHECK

// ---- Definitions ----
template <typename Key, typename Value>
void test_insert_and_check(BinarySearchTree<Key, Value>& bst,
                           std::set<Key>& expected,
                           const Key& k,
                           const Value& v) {
    bst.addNode(k, v);
    expected.insert(k);
    CHECK(bst.getCount() == expected.size());
}

template <typename Key, typename Value>
void test_insert_expect_count_and_contains(BinarySearchTree<Key, Value>& bst,
                                           std::set<Key>& expected,
                                           const Key& k,
                                           const Value& v) {
    bst.addNode(k, v);
    expected.insert(k);
    CHECK(bst.getCount() == expected.size());
    CHECK(bst.contains(k));
}

template <typename Key, typename Value>
void test_simple_insert(BinarySearchTree<Key, Value>& bst,
                        const Key& k,
                        const Value& v) {
    bst.addNode(k, v);
}

// Explicit template instantiation for allowed types
// (Key=int, Value=std::string)
template void test_insert_and_check<int, std::string>(BinarySearchTree<int, std::string>&,
                                                      std::set<int>&, const int&, const std::string&);

template void test_insert_expect_count_and_contains<int, std::string>(BinarySearchTree<int, std::string>&,
                                                                      std::set<int>&, const int&, const std::string&);

template void test_simple_insert<int, std::string>(BinarySearchTree<int, std::string>&, const int&, const std::string&);

// (Key=char, Value=int)
template void test_insert_and_check<char, int>(BinarySearchTree<char, int>&,
                                               std::set<char>&, const char&, const int&);

template void test_insert_expect_count_and_contains<char, int>(BinarySearchTree<char, int>&,
                                                               std::set<char>&, const char&, const int&);

template void test_simple_insert<char, int>(BinarySearchTree<char, int>&, const char&, const int&);

// (Key=float, Value=std::string)
template void test_insert_and_check<float, std::string>(BinarySearchTree<float, std::string>&,
                                                        std::set<float>&, const float&, const std::string&);

template void test_insert_expect_count_and_contains<float, std::string>(BinarySearchTree<float, std::string>&,
                                                                        std::set<float>&, const float&, const std::string&);

template void test_simple_insert<float, std::string>(BinarySearchTree<float, std::string>&, const float&, const std::string&);

// (Key=std::string, Value=std::string)
template void test_insert_and_check<std::string, std::string>(BinarySearchTree<std::string, std::string>&,
                                                              std::set<std::string>&, const std::string&, const std::string&);

template void test_insert_expect_count_and_contains<std::string, std::string>(BinarySearchTree<std::string, std::string>&,
                                                                              std::set<std::string>&, const std::string&, const std::string&);

template void test_simple_insert<std::string, std::string>(BinarySearchTree<std::string, std::string>&, const std::string&, const std::string&);