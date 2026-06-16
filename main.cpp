#define DOCTEST_CONFIG_IMPLEMENT
#include "main.h"

int main(int argc, char** argv) {
    doctest::Context context;
    context.applyCommandLine(argc, argv);

    std::cout << "Running Binary Search Tree tests...\n";
    const int test_result = context.run();

    if (context.shouldExit()) {
        return test_result;
    }

    if (test_result != 0) {
        std::cout << "\nTests failed. Skipping demo.\n";
        return test_result;
    }

    std::cout << "\nBinary Search Tree Demo\n";
    std::cout << "-----------------------\n";

    BinarySearchTree<int, std::string> bst;
    std::cout << "Tree is empty: " << std::boolalpha << bst.isEmpty() << '\n';

    bst.addNode(10, "Ten");
    bst.addNode(5, "Five");
    bst.addNode(15, "Fifteen");
    std::cout << "Inserted keys: 10, 5, 15\n";
    std::cout << "Tree is empty: " << bst.isEmpty() << '\n';

    std::string value;
    if (bst.getNode(5, value)) {
        std::cout << "Found key 5 with value: " << value << '\n';
    } else {
        std::cout << "Key 5 not found.\n";
    }

    std::cout << "Contains key 15: " << bst.contains(15) << '\n';

    std::cout << "\nInitial tree:\n";
    bst.displayTree();

    std::cout << "\nRemoving root key 10...\n";
    bst.removeNode(10);

    std::cout << "\nTree after removal:\n";
    bst.displayTree();

    if (bst.getNode(10, value)) {
        std::cout << "Found key 10 with value: " << value << '\n';
    } else {
        std::cout << "Key 10 not found.\n";
    }

    std::cout << "Contains key 10: " << bst.contains(10) << '\n';

    std::cout << "\nClearing tree...\n";
    bst.clear();
    std::cout << "Tree is empty: " << bst.isEmpty() << '\n';

    std::cout << "\nBinary Search Tree Demo Complete\n";

    return test_result;
}
