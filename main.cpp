/* *************************************************
*  Name: Shayene Johnson
*  Assignment: Assignment 5
*  Purpose: Main program for testing a
*           generic binary search tree template
************************************************* */

#include "main.h"

int main() {
    std::cout << "Binary Search Tree Assignment Start" << std::endl;

    // make a binary search tree with int, string
    BinarySearchTree<int, std::string> bst;

    std::cout << "isEmpty: " << bst.isEmpty() <<std::endl;
    //add a node
    // this only works because addNode hardcode to add the root
    // you need to implement the recursive addNode method
    // to build a whole tree
    bst.addNode(5, "five");
    bst.addNode(3, "three");
    bst.addNode(4, "four");
    bst.addNode(8, "eight");
    bst.addNode(6, "six");
    bst.addNode(5, "five");
    bst.addNode(9, "nine");
    bst.addNode(2, "two");
    // if you try to add another node as-is, it will not work
    // until you implement the recursive addNode method

    std::cout << "isEmpty: " << bst.isEmpty() <<std::endl;
    std::cout << "getCount: " << bst.getCount() <<std::endl;
    std::cout << "getHeight: " << bst.getHeight() <<std::endl;

    // process preorder
    bst.preOrder();
    std::cout << "preOrder End" << std::endl;

    // process inorder
    // bst.inOrder();
    // std::cout << "inOrder End" << std::endl;

    // process postorder
    // bst.postOrder();
    // std::cout << "postOrder End" << std::endl;

    // get root data
    int key;
    std::string value;
    if (bst.getRootData(key, value)) {
        std::cout << "Root data: " << key << ": " << value << std::endl;
    } else {
        std::cout << "No root data, tree is empty" << std::endl;
    }

    // clear the tree
    bst.clear();


    std::cout << "Binary Search Tree Assignment Done" << std::endl;
    return 0;
}
