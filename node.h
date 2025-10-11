/* *************************************************
*  Name: Shayene Johnson
*  Assignment: Assignment 5
*  Purpose: Declaration for Node Struct
************************************************* */

#ifndef NODE_H
#define NODE_H

template <typename Key, typename Value>
struct Node {
    Key key;
    Value value;
    Node *left;
    Node *right;

    Node(const Key& k, const Value& v)
        : key(k), value(v), left(nullptr), right(nullptr) {}
};

#endif //NODE_H
