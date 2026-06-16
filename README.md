# Binary Search Tree (C++ Template)

A generic, templated binary search tree implemented in C++17, paired with a
unit-test suite built on the [doctest](https://github.com/doctest/doctest)
framework.

## Overview

This project implements a `BinarySearchTree<Key, Value>` class template that
stores key/value pairs in an unbalanced binary search tree ordered by key. It supports
insertion, lookup, removal, traversal, and several queries (size, height,
emptiness, membership). The accompanying `main` program runs the full test
suite and then prints a short scripted demo of the tree in action. The class
is written as a template and is tested across multiple key/value type
combinations (`int`, `char`, `float`, `std::string`).

## Features

- Insert nodes (`addNode`), with duplicate keys updating the existing value
- Look up a value by key (`getNode`) and test membership (`contains`)
- Remove nodes (`removeNode`), including nodes with zero, one, or two children
- Clear the entire tree (`clear`)
- Query the root data, node count (`getCount`), height (`getHeight`), and
  emptiness (`isEmpty`)
- Traversals: in-order, pre-order, and post-order printing
- Pretty-printed tree display (`displayTree`)

## Technologies

- **Language:** C++17
- **Testing framework:** doctest (vendored as the single header `doctest.h`)
- **Build:** CMake (3.22+), or a direct `g++` invocation

## Concepts Demonstrated

- Object-oriented programming (encapsulated `BinarySearchTree` class)
- C++ templates / generic programming (works across multiple key/value types)
- Data structures (binary search tree, `Node` struct)
- Recursion (insertion, removal, traversal, height, search)
- Pointers and dynamic memory management (`new`/`delete`, destructor cleanup)
- Explicit template instantiation
- Unit testing, including templated test cases (`TEST_CASE_TEMPLATE`) and
  subcases

## Project Structure

| File | Description |
| --- | --- |
| `main.cpp` / `main.h` | Application driver: runs the test suite, then a BST demo |
| `binarysearchtree.h` / `binarysearchtree.cpp` | The `BinarySearchTree` class template |
| `node.h` | The `Node` struct template used by the tree |
| `tests.h` / `tests.cpp` | doctest unit tests for the tree |
| `test_suite_helper_functions.h` / `.cpp` | Shared helpers and constants for the tests |
| `doctest.h` | Vendored doctest single-header testing framework |
| `CMakeLists.txt` | CMake build definition |

## Requirements

- A C++17-capable compiler (e.g. `g++` or `clang++`)
- CMake 3.22 or newer (only if building via CMake)

No external libraries need to be installed; doctest is included in the
repository as a single header.

## Installation and Setup

Clone the repository and change into the project directory:

```sh
git clone <your-repository-url>
cd cpp-binary-search-tree
```

## Running the Project

### Option A — CMake

```sh
cmake -S . -B build
cmake --build build
./build/bst_demo
```

### Option B — Direct compilation with g++

```sh
g++ -std=c++17 -I. main.cpp binarysearchtree.cpp tests.cpp test_suite_helper_functions.cpp -o bst_demo
./bst_demo
```

Running `bst_demo` first executes the full test suite (doctest) and then prints
the demonstration described below.

## Running Tests

The unit tests are compiled into the `bst_demo` executable and run automatically
each time it starts (doctest is invoked from `main`). If the tests fail, the demo
is skipped. To run the tests, simply build and run the program using either
option above.

These tests were built and run during packaging and **all pass**:

```
[doctest] test cases:  50 |  50 passed | 0 failed | 0 skipped
[doctest] assertions: 915 | 915 passed | 0 failed |
[doctest] Status: SUCCESS!
```

## Example Output

After the test summary, the program prints a demonstration (excerpt):

```
Binary Search Tree Demo
-----------------------
Tree is empty: true
Inserted keys: 10, 5, 15
Tree is empty: false
Found key 5 with value: Five
Contains key 15: true

Initial tree:

--- Binary Search Tree ---
Inorder (Left → Root → Right):
5: Five
10: Ten
15: Fifteen
Preorder (Root → Left → Right):
10: Ten
5: Five
15: Fifteen
Postorder (Left → Right → Root):
5: Five
15: Fifteen
10: Ten
Node count: 3
Tree height: 2
...
Binary Search Tree Demo Complete
```

## Academic Context

> This project was originally completed as an academic data structures
> assignment and later repackaged for portfolio review. The original
> implementation and behavior have been preserved, with documentation and build
> instructions added for easier review.

## Limitations

- The tree is an unbalanced binary search tree; performance degrades toward
  O(n) for already-sorted insertions.
- Traversals print to standard output rather than returning iterable results.
- The supported key/value type combinations are fixed via explicit template
  instantiation in `binarysearchtree.cpp`.

## Possible Future Improvements

These are potential future directions, not currently implemented features:

- Self-balancing variants (AVL or red-black tree)
- Iterator support and traversal methods that return collections
- A header-only template layout to remove explicit instantiation constraints
- Copy/move constructors and assignment operators

## Status

Complete and passing all included tests. Maintained as a portfolio-ready academic project.
