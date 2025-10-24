/* *************************************************
*  Name: Shayene Johnson
*  Assignment: Assignment 5
*  Purpose: Declaration file for
*           binarysearchtree.cpp
************************************************* */

#ifndef BST_H
#define BST_H

// Standard
#include <iostream>

// Local
#include "node.h"

template <typename Key, typename Value>
class BinarySearchTree {

public:

    /**********************
     * Constructors/Destructor
     **********************/

    BinarySearchTree();
    ~BinarySearchTree();

    /**********************
    Getters/Accessors
    ***********************/

    bool getRootData(Key&, Value&);
    bool isEmpty();
    int  getCount() const;
    int  getHeight();
    bool getNode(const Key&, Value&);
    bool contains(const Key&);

    /**********************
    Setters/Mutators
    ***********************/

    void clear();
    void addNode(const Key&, const Value&);
    bool removeNode(const Key&);

    /**********************
    Printing Methods
    ***********************/

    void displayTree();
    void inOrder();
    void preOrder();
    void postOrder();


private:

    /**********************
    Methods
    ***********************/

    Node<Key, Value>* addNode(Node<Key, Value>*, Node<Key, Value>**);
    Node<Key, Value>* removeNode(Key&, Node<Key, Value>*);

    bool getNode(const Key&, Value&, Node<Key, Value>*);
    bool contains(const Key&, Node<Key, Value>*);
    int  getHeight(Node<Key, Value>*);

    void clear(Node<Key, Value>*);
    void inOrder(Node<Key, Value>*);
    void preOrder(Node<Key, Value>*);
    void postOrder(Node<Key, Value>*);

    /**********************
    Attributes
    ***********************/

    int count;
    Node<Key, Value>* root;

};

#endif //BST_H