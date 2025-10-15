/* *************************************************
*  Name: Shayene Johnson
*  Assignment: Assignment 5
*  Purpose: Implementation for a
*           generic binary search tree template
************************************************* */

#include "binarysearchtree.h"

template <typename Key, typename Value>
BinarySearchTree<Key, Value>::BinarySearchTree() : count(0), root(nullptr) {
}

template <typename Key, typename Value>
BinarySearchTree<Key, Value>::~BinarySearchTree() {
    clear();
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::clear() {
    clear(root);
    root = nullptr;
    count = 0;
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::clear(Node<Key, Value>* node) {
    if (node) {
        clear(node->left);
        clear(node->right);
        delete node;
    };
}


template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::addNode(const Key& key, const Value& value) {
    // this is done, you need to implement the private addNode method below
    // then erase these comments and make a proper function comment block
    Node<Key, Value>* newNode = new Node<Key, Value>(key, value);
    root = addNode(root, &newNode);
}


template <typename Key, typename Value>
Node<Key, Value>* BinarySearchTree<Key, Value>::addNode(Node<Key, Value>* node, Node<Key, Value>** newNode) {
    // you need to implement this method
    // the return below will only attach to the root
    // you need to build a recursive method to find the correct
    // location to add the new node
    // however, you can use this as is to see how something is
    // added to the tree at the root.

    Node<Key, Value>* result = node;

    if (!node) {
        result = *newNode;
        *newNode = nullptr;
        count++;
    }
    else if ((*newNode)->key < node->key) {
        node->left = addNode(node->left, newNode);
    }
    else if (node->key < (*newNode)->key) {
        node->right = addNode(node->right, newNode);
    }
    else {
        // Duplicate key found
        node->value = (*newNode)->value;
        delete *newNode;
        *newNode = nullptr;
    }

    return result;

    // return *newNode;

}

template <typename Key, typename Value>
bool BinarySearchTree<Key, Value>::getRootData(Key& key, Value& value) {
    bool success = false;
    if (root) {
        key = root->key;
        value = root->value;
        success = true;
    }
    return success;
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::inOrder() {
    inOrder(root);
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::preOrder() {
    preOrder(root);
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::postOrder() {
    postOrder(root);
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::inOrder(Node<Key, Value>* node) {
    if (node) {
        inOrder(node->left);
        std::cout << node->key << ": " << node->value << std::endl;
        inOrder(node->right);
    }
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::preOrder(Node<Key, Value>* node) {
    if (node) {
        std::cout << node->key << ": " << node->value << std::endl;
        preOrder(node->left);
        preOrder(node->right);
    }
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::postOrder(Node<Key, Value>* node) {
    if (node) {
        postOrder(node->left);
        postOrder(node->right);
        std::cout << node->key << ": " << node->value << std::endl;
    }
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::displayTree() {
    std::cout << "\n--- Binary Search Tree ---\n";

    std::cout << "Inorder (Left → Root → Right): " << std::endl;
    inOrder();

    std::cout << "Preorder (Root → Left → Right): " << std::endl;
    preOrder();

    std::cout << "Postorder (Left → Right → Root): " << std::endl;
    postOrder();

    std::cout << "Node count: " << getCount() << std::endl;
    std::cout << "Tree height: " << getHeight() << std::endl;
}

template <typename Key, typename Value>
bool BinarySearchTree<Key, Value>::isEmpty() {
    bool empty = false;

    if (!root) {
        empty = true;
    }

    return empty;
}

template <typename Key, typename Value>
int BinarySearchTree<Key, Value>::getCount() const {
    return count;
}

template <typename Key, typename Value>
int BinarySearchTree<Key, Value>::getHeight() {
    int height = getHeight(root);
    return height;
}

template <typename Key, typename Value>
int BinarySearchTree<Key, Value>::getHeight(Node<Key, Value>* node) {
    int result = 0;

    if (node) {
        int leftHeight = getHeight(node->left);
        int rightHeight = getHeight(node->right);

        // Height = 1 + the larger of the two subtree heights
        if (leftHeight > rightHeight) {
            result = leftHeight + 1;
        } else {
            result = rightHeight + 1;
        }
    }

    return result;  // single return
}

template <typename Key, typename Value>
bool BinarySearchTree<Key, Value>::contains(const Key& key) {
    bool found = false;
    found = contains(key, root);
    return found;
}

template <typename Key, typename Value>
bool BinarySearchTree<Key, Value>::contains(const Key& key, Node<Key, Value>* node) {
    bool result = false;

    if (node) {
        if (key < node->key) {
            result = contains(key, node->left);
        }
        else if (node->key < key) {
            result = contains(key, node->right);
        }
        else {
            result = true;  // found match
        }
    }

    return result;
}

template <typename Key, typename Value>
bool BinarySearchTree<Key, Value>::getNode(const Key& key, Value& value) {
    bool found = false;
    found = getNode(key, value, root);
    return found;
}

template <typename Key, typename Value>
bool BinarySearchTree<Key, Value>::getNode(const Key& key, Value& value, Node<Key, Value>* node) {
    bool result = false;

    if (node) {
        if (key < node->key) {
            result = getNode(key, value, node->left);
        }
        else if (node->key < key) {
            result = getNode(key, value, node->right);
        }
        else {
            // Match found — assign value by reference
            value = node->value;
            result = true;
        }
    }

    return result;  // one return per function
}

template <typename Key, typename Value>
bool BinarySearchTree<Key, Value>::removeNode(const Key& key) {
    bool removed = false;
    int before = count;

    Key k = key;
    root = removeNode(k, root);

    if (count < before) {
        removed = true;
    }

    return removed;
}

template <typename Key, typename Value>
Node<Key, Value>* BinarySearchTree<Key, Value>::removeNode(Key& key, Node<Key, Value>* node) {
    Node<Key, Value>* result = node;  // one-return style

    if (node != nullptr) {
        if (key < node->key) {
            node->left  = removeNode(key, node->left);
        }
        else if (node->key < key) {
            node->right = removeNode(key, node->right);
        }
        else {
            // ==== Found the node to delete ====

            // Case A: no left child
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                result = nullptr;
                count--;
            }
            // Case B: one child (right only)
            else if (node->left == nullptr) {
                Node<Key, Value>* child = node->right;
                delete node;
                result = child;
                count--;
            }
            // Case B: one child (left only)
            else if (node->right == nullptr) {
                Node<Key, Value>* child = node->left;
                delete node;
                result = child;
                count--;
            }
            // Case C: two children — replace with inorder successor
            else {
                // find min in right subtree
                Node<Key, Value>* succ = node->right;
                while (succ->left != nullptr) {
                    succ = succ->left;
                }

                node->key   = succ->key;
                node->value = succ->value;

                Key succKey = succ->key;
                node->right = removeNode(succKey, node->right);

                result = node;
                // NOTE: count is decremented in the recursive deletion that actually frees succ
            }
        }
    }

    return result;
}


// Explicit template instantiation for allowed types
template class BinarySearchTree<int, std::string>;
template class BinarySearchTree<char, int>;
template class BinarySearchTree<float, std::string>;
template class BinarySearchTree<std::string, std::string>;

