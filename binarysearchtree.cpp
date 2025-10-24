/* *************************************************
*  Name: Shayene Johnson
*  Assignment: Assignment 5
*  Purpose: Implementation for a
*           generic binary search tree template
************************************************* */

#include "binarysearchtree.h"

template <typename Key, typename Value>
BinarySearchTree<Key, Value>::BinarySearchTree() : count(0), root(nullptr) {
    /* **************************
     * Default constructor that
     * initializes an empty binary
     * search tree with root set to
     * nullptr and node count to 0.
     *
     * @param na : na
     * @exception na : na
     * @return na : na
     ****************************/
}

template <typename Key, typename Value>
BinarySearchTree<Key, Value>::~BinarySearchTree() {
    /* **************************
     * Destructor that clears the
     * binary search tree and frees
     * all dynamically allocated
     * nodes from memory.
     *
     * @param na : na
     * @exception na : na
     * @return na : na
     ****************************/
    clear();
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::clear() {
    /* **************************
     * Removes all nodes from the
     * binary search tree by calling
     * the recursive clear helper
     * function and resets root and
     * count values to default.
     *
     * @param na : na
     * @exception na : na
     * @return void : clears tree
     ****************************/
    clear(root);
    root = nullptr;
    count = 0;
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::clear(Node<Key, Value>* node) {
    /* **************************
     * Recursive helper that deletes
     * all nodes from the binary
     * search tree using postorder
     * traversal to ensure children
     * are freed before their parent.
     *
     * @param Node<Key,Value>* : node
     * @exception na : na
     * @return void : clears subtree
     ****************************/
    if (node) {
        clear(node->left);
        clear(node->right);
        delete node;
    };
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::addNode(const Key& key, const Value& value) {
    /* **************************
     * Adds a node containing the
     * provided key and value into
     * the binary search tree,
     * maintaining sorted order.
     *
     * @param const Key& : key
     * @param const Value& : value
     * @exception na : na
     * @return void : inserts node
     ****************************/
    auto* newNode = new Node<Key, Value>(key, value);
    root = addNode(root, &newNode);
}

template <typename Key, typename Value>
Node<Key, Value>* BinarySearchTree<Key, Value>::addNode(Node<Key, Value>* node, Node<Key, Value>** newNode) {
    /* **************************
     * Recursive helper that finds
     * the correct position to insert
     * a new node in the binary search
     * tree, replacing duplicates.
     *
     * @param Node<Key,Value>* : node
     * @param Node<Key,Value>** : newNode
     * @exception na : na
     * @return Node<Key,Value>* : updated subtree root
     ****************************/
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
        node->value = (*newNode)->value;
        delete *newNode;
        *newNode = nullptr;
    }

    return result;
}

template <typename Key, typename Value>
bool BinarySearchTree<Key, Value>::getRootData(Key& key, Value& value) {
    /* **************************
     * Retrieves the key and value
     * stored in the root node of
     * the binary search tree if
     * it exists, else returns false.
     *
     * @param Key& : key
     * @param Value& : value
     * @exception na : na
     * @return bool : true if found
     ****************************/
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
    /* **************************
     * Displays all nodes in the
     * binary search tree using
     * inorder traversal (Left,
     * Root, Right) order.
     *
     * @param na : na
     * @exception na : na
     * @return void : prints nodes
     ****************************/
    inOrder(root);
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::preOrder() {
    /* **************************
     * Displays all nodes in the
     * binary search tree using
     * preorder traversal (Root,
     * Left, Right) order.
     *
     * @param na : na
     * @exception na : na
     * @return void : prints nodes
     ****************************/
    preOrder(root);
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::postOrder() {
    /* **************************
     * Displays all nodes in the
     * binary search tree using
     * postorder traversal (Left,
     * Right, Root) order.
     *
     * @param na : na
     * @exception na : na
     * @return void : prints nodes
     ****************************/
    postOrder(root);
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::inOrder(Node<Key, Value>* node) {
    /* **************************
     * Recursive inorder traversal
     * helper that prints node data
     * in ascending order by key.
     *
     * @param Node<Key,Value>* : node
     * @exception na : na
     * @return void : prints subtree
     ****************************/
    if (node) {
        inOrder(node->left);
        std::cout << node->key << ": " << node->value << std::endl;
        inOrder(node->right);
    }
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::preOrder(Node<Key, Value>* node) {
    /* **************************
     * Recursive preorder traversal
     * helper that prints node data
     * before visiting its children.
     *
     * @param Node<Key,Value>* : node
     * @exception na : na
     * @return void : prints subtree
     ****************************/
    if (node) {
        std::cout << node->key << ": " << node->value << std::endl;
        preOrder(node->left);
        preOrder(node->right);
    }
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::postOrder(Node<Key, Value>* node) {
    /* **************************
     * Recursive postorder traversal
     * helper that prints node data
     * after visiting all children.
     *
     * @param Node<Key,Value>* : node
     * @exception na : na
     * @return void : prints subtree
     ****************************/
    if (node) {
        postOrder(node->left);
        postOrder(node->right);
        std::cout << node->key << ": " << node->value << std::endl;
    }
}

template <typename Key, typename Value>
void BinarySearchTree<Key, Value>::displayTree() {
    /* **************************
     * Displays the binary search
     * tree contents using inorder,
     * preorder, and postorder
     * traversals with summary info.
     *
     * @param na : na
     * @exception na : na
     * @return void : prints tree
     ****************************/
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
    /* **************************
     * Checks whether the binary
     * search tree contains any
     * nodes or is completely empty.
     *
     * @param na : na
     * @exception na : na
     * @return bool : true if empty
     ****************************/
    bool empty = false;

    if (!root) {
        empty = true;
    }

    return empty;
}

template <typename Key, typename Value>
int BinarySearchTree<Key, Value>::getCount() const {
    /* **************************
     * Returns the number of nodes
     * currently stored in the
     * binary search tree.
     *
     * @param na : na
     * @exception na : na
     * @return int : node count
     ****************************/
    return count;
}

template <typename Key, typename Value>
int BinarySearchTree<Key, Value>::getHeight() {
    /* **************************
     * Calculates and returns the
     * height of the binary search
     * tree from its root node.
     *
     * @param na : na
     * @exception na : na
     * @return int : tree height
     ****************************/
    int height = getHeight(root);
    return height;
}

template <typename Key, typename Value>
int BinarySearchTree<Key, Value>::getHeight(Node<Key, Value>* node) {
    /* **************************
     * Recursive helper that
     * calculates the height of the
     * binary search tree starting
     * from a given node.
     *
     * @param Node<Key,Value>* : node
     * @exception na : na
     * @return int : subtree height
     ****************************/
    int result = 0;

    if (node) {
        int leftHeight = getHeight(node->left);
        int rightHeight = getHeight(node->right);

        if (leftHeight > rightHeight) {
            result = leftHeight + 1;
        } else {
            result = rightHeight + 1;
        }
    }

    return result;
}

template <typename Key, typename Value>
bool BinarySearchTree<Key, Value>::contains(const Key& key) {
    /* **************************
     * Determines whether a given
     * key exists within the binary
     * search tree.
     *
     * @param const Key& : key
     * @exception na : na
     * @return bool : true if found
     ****************************/
    bool found = false;
    found = contains(key, root);
    return found;
}

template <typename Key, typename Value>
bool BinarySearchTree<Key, Value>::contains(const Key& key, Node<Key, Value>* node) {
    /* **************************
     * Recursive helper that checks
     * if the specified key exists
     * in the binary search tree
     * starting from the given node.
     *
     * @param const Key& : key
     * @param Node<Key,Value>* : node
     * @exception na : na
     * @return bool : true if found
     ****************************/
    bool result = false;

    if (node) {
        if (key < node->key) {
            result = contains(key, node->left);
        }
        else if (node->key < key) {
            result = contains(key, node->right);
        }
        else {
            result = true;
        }
    }

    return result;
}

template <typename Key, typename Value>
bool BinarySearchTree<Key, Value>::getNode(const Key& key, Value& value) {
    /* **************************
     * Retrieves the value matching
     * the specified key from the
     * binary search tree if found.
     *
     * @param const Key& : key
     * @param Value& : value
     * @exception na : na
     * @return bool : true if found
     ****************************/
    bool found = false;
    found = getNode(key, value, root);
    return found;
}

template <typename Key, typename Value>
bool BinarySearchTree<Key, Value>::getNode(const Key& key, Value& value,
                                           Node<Key, Value>* node) {
    /* **************************
     * Recursive helper that finds
     * a node matching the specified
     * key and returns its value via
     * reference if found.
     *
     * @param const Key& : key
     * @param Value& : value
     * @param Node<Key,Value>* : node
     * @exception na : na
     * @return bool : true if found
     ****************************/
    bool result = false;

    if (node) {
        if (key < node->key) {
            result = getNode(key, value, node->left);
        }
        else if (node->key < key) {
            result = getNode(key, value, node->right);
        }
        else {
            value = node->value;
            result = true;
        }
    }

    return result;
}

template <typename Key, typename Value>
bool BinarySearchTree<Key, Value>::removeNode(const Key& key) {
    /* **************************
     * Removes a node matching the
     * given key from the binary
     * search tree if it exists.
     *
     * @param const Key& : key
     * @exception na : na
     * @return bool : true if removed
     ****************************/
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
    /* **************************
     * Recursive helper that removes
     * a node matching the specified
     * key and rebalances links to
     * maintain the BST structure.
     *
     * @param Key& : key
     * @param Node<Key,Value>* : node
     * @exception na : na
     * @return Node<Key,Value>* :
     * updated subtree root
     ****************************/

    Node<Key, Value>* result = node;

    if (node != nullptr) {
        if (key < node->key) {
            node->left  = removeNode(key, node->left);
        }
        else if (node->key < key) {
            node->right = removeNode(key, node->right);
        }
        else {

            // Case A: no left or right child
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                result = nullptr;
                count--;
            }
            // Case B: one right child only
            else if (node->left == nullptr) {
                Node<Key, Value>* child = node->right;
                delete node;
                result = child;
                count--;
            }
            // Case B: one left child only
            else if (node->right == nullptr) {
                Node<Key, Value>* child = node->left;
                delete node;
                result = child;
                count--;
            }
            // Case C: two children — replace
            // with inorder successor
            else {
                Node<Key, Value>* succ = node->right;
                while (succ->left != nullptr) {
                    succ = succ->left;
                }

                node->key   = succ->key;
                node->value = succ->value;

                Key succKey = succ->key;
                node->right = removeNode(succKey, node->right);

                result = node;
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

