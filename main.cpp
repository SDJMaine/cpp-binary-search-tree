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

    std::cout << "App starting...\n";
    std::cout << "Binary Search Tree Assignment Start" << std::endl;

    doctest::Context ctx;
    ctx.applyCommandLine(argc, argv);
    int test_result = ctx.run();

    std::cout << std::endl;
    std::cout << "Binary Search Tree Demo:" << std::endl;

    BinarySearchTree<int, std::string> bst;
    std::cout << "BST is empty: " << bst.isEmpty() << std::endl;

    bst.addNode(10, "Ten");
    bst.addNode(5, "Five");
    bst.addNode(15, "Fifteen");

    std::cout << "BST is empty: " << bst.isEmpty() << std::endl;

    std::string value;
    if (bst.getNode(5, value)) {
        std::cout << "Found key 5 with value: " << value << std::endl;
    } else {
        std::cout << "Key 5 not found." << std::endl;
    }

    std::cout << "BST contains key 15: " << bst.contains(15) << std::endl;

    bst.displayTree();
    bst.removeNode(10);

    bst.displayTree();

    if (bst.getNode(10, value)) {
        std::cout << "Found key 10 with value: " << value << std::endl;
    } else {
        std::cout << "Key 10 not found." << std::endl;
    }

    std::cout << "BST contains key 10: " << bst.contains(10) << std::endl;

    bst.clear();
    bst.displayTree();

    std::cout << "Binary Search Tree Assignment Done" << std::endl;

    return 0;
}
