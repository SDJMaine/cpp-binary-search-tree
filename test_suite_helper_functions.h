/* *************************************************
*  Name: Shayene Johnson
*  Assignment: Assignment 5
*  Purpose: Declaration file for
*           doctest_test_suite_helper_functions.cpp
************************************************* */

#ifndef A5_TEST_SUITE_HELPER_FUNCTIONS_H
#define A5_TEST_SUITE_HELPER_FUNCTIONS_H

// Standard
#include <string>
#include <vector>
#include <algorithm>
#include <utility>
#include <set>

// Local
#include "binarysearchtree.h"
#include "doctest.h"
#include "doctest_test_helpers.h"

// Helper Functions & Test Datasets
template <typename Key>
std::vector<Key> keys();

template <typename Key>
Key missing_key();

template <typename Value>
Value val(int);

template <typename Key, typename Value>
void test_insert_and_check(BinarySearchTree<Key, Value>&, std::set<Key>&, const Key&, const Value&);

template <typename Key, typename Value>
void test_insert_expect_count_and_contains(BinarySearchTree<Key, Value>&, std::set<Key>&, const Key&, const Value&);

template <typename Key, typename Value>
void test_simple_insert(BinarySearchTree<Key, Value>&, const Key&, const Value&);

#endif //A5_TEST_SUITE_HELPER_FUNCTIONS_H