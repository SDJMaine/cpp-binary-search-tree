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

    bool isEmpty();
    [[nodiscard]] int getCount() const;
    void displayTree(); // call all three traversals: inOrder, postOrder, preOrder. Prints tree height and count.

    bool removeNode(const Key&);
    bool getNode(const Key&, const Value&);
    bool contains(const Key&);

    int getHeight();

    void preOrder();
    void postOrder();


private:
    int count;
    Node<Key, Value>* root;

    void clear(Node<Key, Value>*);
    Node<Key, Value>* addNode(Node<Key, Value>*, Node<Key, Value>**);
    void inOrder(Node<Key, Value>*);

    Node<Key, Value>* removeNode(Key&, Node<Key, Value>*);
    bool getNode(Key&, const Value&, Node<Key, Value>*);
    bool contains(const Key&, Node<Key, Value>*);
    int getHeight(Node<Key, Value>*);
    void preOrder(Node<Key, Value>*);
    void postOrder(Node<Key, Value>*);

};



#endif //BST_H