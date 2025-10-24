

#ifndef A5_TEST_SUITE_HELPER_FUNCTIONS_H
#define A5_TEST_SUITE_HELPER_FUNCTIONS_H


#include <string>
#include <vector>
#include <algorithm>
#include <utility>
#include <set>
#include "binarysearchtree.h"
#include "doctest.h"

// Inserts (k,v), updates expected, and CHECKs count.
template <typename Key, typename Value>
void test_insert_and_check(BinarySearchTree<Key, Value>& bst,
                           std::set<Key>& expected,
                           const Key& k,
                           const Value& v);

// Inserts (k,v), updates expected, and CHECKs count and contains(k).
template <typename Key, typename Value>
void test_insert_expect_count_and_contains(BinarySearchTree<Key, Value>& bst,
                                           std::set<Key>& expected,
                                           const Key& k,
                                           const Value& v);

// Simple insert without touching expected or doing CHECKs.
template <typename Key, typename Value>
void test_simple_insert(BinarySearchTree<Key, Value>& bst,
                        const Key& k,
                        const Value& v);
#endif //A5_TEST_SUITE_HELPER_FUNCTIONS_H