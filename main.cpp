/* *************************************************
*  Name: Shayene Johnson
*  Assignment: Assignment 5
*  Purpose: Main program for testing a
*           generic binary search tree template
************************************************* */

#define DOCTEST_CONFIG_IMPLEMENT
#include "main.h"

int main(int argc, char** argv) {
    /* **********************************
     * This function is the application driver.
     *
     * @param na : na
     * @exception na : na
     * @return (int) : application exit code
     * **********************************/

    // 1) Run doctest
    doctest::Context ctx;
    ctx.applyCommandLine(argc, argv);
    int test_result = ctx.run();      // runs all TEST_CASEs in your project

    std::cout << "Test results: " << test_result << std::endl;

    // print to console test result variable

    // 2) Your normal program logic goes here (still in the same main)
    std::cout << "App starting...\n";

    std::cout << "Binary Search Tree Assignment Start" << std::endl;

    // std::string testGet = "Empty";
    //
    // // make a binary search tree with int, string
    // BinarySearchTree<int, std::string> bst;
    //
    // std::cout << "isEmpty: " << bst.isEmpty() <<std::endl;
    // //add a node
    // // this only works because addNode hardcode to add the root
    // // you need to implement the recursive addNode method
    // // to build a whole tree
    // bst.addNode(5, "five");
    // bst.addNode(3, "three");
    // bst.addNode(4, "four");
    // bst.addNode(8, "eight");
    // bst.addNode(6, "six");
    // bst.addNode(5, "five");
    // bst.addNode(9, "nine");
    // bst.addNode(2, "two");
    // // if you try to add another node as-is, it will not work
    // // until you implement the recursive addNode method
    //
    // std::cout << "isEmpty: " << bst.isEmpty() <<std::endl;
    // std::cout << "contains 3: " << bst.contains(3) <<std::endl;
    // bst.displayTree();
    // // std::cout << "contains 9: " << bst.contains(9) <<std::endl;
    // // std::cout << "contains 10: " << bst.contains(10) <<std::endl;
    // // std::cout << "getNode 2: " << bst.getNode(2, testGet)<<std::endl;
    // // std::cout << "getNode 2: " << bst.getNode(10, testGet)<<std::endl;
    // // std::cout << "If getNode works, this should say the number two: " << testGet <<std::endl;
    // std::cout << "removeNode 3: " << bst.removeNode(3) <<std::endl;
    // std::cout << "removeNode 10: " << bst.removeNode(10) <<std::endl;
    // std::cout << "contains 3: " << bst.contains(3) <<std::endl;
    // bst.displayTree();
    //
    // // get root data
    // int key;
    // std::string value;
    // if (bst.getRootData(key, value)) {
    //     std::cout << "Root data: " << key << ": " << value << std::endl;
    // } else {
    //     std::cout << "No root data, tree is empty" << std::endl;
    // }
    //
    // // clear the tree
    // bst.clear();


    std::cout << "Binary Search Tree Assignment Done" << std::endl;
    return 0;
}
