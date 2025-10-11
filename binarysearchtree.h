/* *************************************************
*  Name: Shayene Johnson
*  Assignment: Assignment 5
*  Purpose: Declaration file for
*           binarysearchtree.cpp
************************************************* */

#ifndef BST_H
#define BST_H

#include <iostream>
#include "node.h"

template <typename Key, typename Value>
class BinarySearchTree {
public:

    BinarySearchTree();
    ~BinarySearchTree();

    void clear();
    void addNode(const Key&, const Value&);
    bool getRootData(Key&, Value&);
    void inOrder();


private:
    int count;
    Node<Key, Value>* root;

    void clear(Node<Key, Value>*);
    Node<Key, Value>* addNode(Node<Key, Value>*, Node<Key, Value>**);
    void inOrder(Node<Key, Value>*);

};



#endif //BST_H