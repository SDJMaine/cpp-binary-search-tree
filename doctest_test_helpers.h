/* *************************************************
*  Name: Shayene Johnson
*  Assignment: Assignment 5
*  Purpose: Declaration file for
*           doctest_test_helpers.cpp
************************************************* */

#ifndef A5_DOCTEST_TEST_HELPERS_H
#define A5_DOCTEST_TEST_HELPERS_H

// Standard
#include <string>
#include <vector>
#include <sstream>

// Local
#include "doctest.h"
#include "binarysearchtree.h"
#include "test_suite_helper_functions.h"

// ---- Constants ----

#define VALUE_ONE 1
#define VALUE_TWO 2
#define VALUE_THREE 3
#define KEY_ONE 0
#define KEY_TWO 1
#define KEY_THREE 2
#define KEY_FOUR 3
#define NODE_HEAD_TEST_VAL 5
#define NODE_HIGH_TEST_VAL 8
#define DUPLICATE_NEW_VAL 99
#define NOT_IN_TREE_VAL 999

// ---- Keys (datasets) ----
template<typename Key> std::vector<Key> keys();
template<typename Key> Key missing_key();

template<> inline std::vector<int> keys<int>() { return {5,3,4,8,6,2}; }
template<> inline int missing_key<int>() { return 99; }

template<> inline std::vector<float> keys<float>() { return {5.f,3.f,4.f,8.f,6.f,2.f}; }
template<> inline float missing_key<float>() { return 99.f; }

template<> inline std::vector<char> keys<char>() { return {'e','c','d','h','f','b'}; }
template<> inline char missing_key<char>() { return 'x'; }

template<> inline std::vector<std::string> keys<std::string>() { return {"Alpha","charlie","delta","hotel","foxtrot","bravo"}; }
template<> inline std::string missing_key<std::string>() { return "missingKey"; }

// ---- Values ----
template<typename Value> Value val(int);
template<> inline std::string val<std::string>(int i){ return "v"+std::to_string(i); }
template<> inline int         val<int>(int i){ return i; }


#endif //A5_DOCTEST_TEST_HELPERS_H