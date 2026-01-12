#include "AVLTree.h"

AVLTree::AVLTree() {
    root = nullptr;
}

// insert logic
// need contains function to check is BST contains a node already before inserting


// checks if node is in tree already through recursive traversal
bool AVLTree::contains(Packet* node, int ip, int severity) const {
    if (!node) return false;

    if (node->severity == severity && node->ip == ip) {
        return true;
    }

    if (severity < node->severity || (severity == node->severity && ip < node->ip)) {
        return contains(node->left, ip, severity);
    } else {
        return contains(node->right, ip, severity);
    }
}


bool AVLTree::insert(int ip, int severity, const std::string &category) {
    if (contains(root, ip, severity)) {
        return false;
    }
    Packet* node = new Packet(ip, category, severity);

    // if root doesn't exist, insert at root

    if (root == nullptr) {
        root = node;
        node->parent = nullptr;
        return true;
    }


    Packet* cur = root;
    Packet* parent = nullptr;
    // find correct parent node
    while (cur != nullptr) {
        parent = cur;
        if (severity < cur->severity ||
            (severity == cur->severity && ip < cur->ip)) {
                cur = cur->left;
        }
        else {
            cur = cur->right;
        }
    }
    // attach node to correct side
    node->parent = parent;
    if (severity < parent->severity ||
        (severity == parent->severity && ip < parent->ip)) {
        parent->left = node;
        }
    else {
        parent->right = node;
    }


    while (parent != nullptr) {
        rebalance(parent);
        parent = parent->parent;
    }

    return true;
}
    
// remove and removeNode

bool AVLTree::remove(int ip, int severity) {
    Packet* node = find(root, ip, severity);
    if (!node) return false;

    removeNode(node);
    return true;
}

void AVLTree::removeNode(Packet* node) {
    if (!node) return;

    Packet* parent = node->parent;

    // no children
    if (!node->left && !node->right) {
        if (!parent) {
            root = nullptr;
        } else {
            ReplaceChild(parent, node, nullptr);
        }
        delete node;
    }

    // one child
    else if (!node->left || !node->right) {
        Packet* child = (node->left ? node->left : node->right);

        if (!parent) {
            root = child;
            child->parent = nullptr;
        } else {
            ReplaceChild(parent, node, child);
        }
        delete node;
    }

    else {
        // in-order successor
        Packet* succ = node->right;
        while (succ->left)
            succ = succ->left;

        // copy successor into this node
        node->ip = succ->ip;
        node->severity = succ->severity;
        node->category = succ->category;

        removeNode(succ);
        return;
    }

    // rebalance going upwards
    while (parent) {
        rebalance(parent);
        parent = parent->parent;
    }
}


// rotation logic
int maxValue(int a, int b) {
    return (a > b) ? a : b;
}

void AVLTree::updateHeight(Packet* node) {
    if (!node) return;

    // zyBooks psuedocode
    int leftHeight = -1;
    if (node->left != nullptr) {
      leftHeight = node->left->height;
    }
    int rightHeight = -1;
    if (node->right != nullptr) {
        rightHeight = node->right->height;
    }
    node->height = maxValue(leftHeight, rightHeight) + 1;
}

bool AVLTree::setChild(Packet* parent, const std::string& whichChild, Packet* child) {
    if (!parent) return false;

    if (whichChild == "left") {
        parent->left = child;
    } 
    else if (whichChild == "right") {
        parent->right = child;
    }
    else {
        return false; // invalid string
    }

    if (child != nullptr) {
        child->parent = parent;
    }

    updateHeight(parent);
    return true;
}

bool AVLTree::ReplaceChild(Packet* parent, Packet* currentChild, Packet* newChild) {
    if (parent->left == currentChild)
       return setChild(parent, "left", newChild);
    else if (parent->right == currentChild)
       return setChild(parent, "right",newChild);
    return false;
 }
 
int AVLTree::getBalance(Packet* node) {
    if (!node) return 0;

    int leftHeight = -1;
    if (node->left != nullptr)
       leftHeight = node->left->height;

    int rightHeight = -1;
    if (node->right != nullptr)
       rightHeight = node->right->height;
    return leftHeight - rightHeight;
 }


// rotations

//zybooks pseudocode
void AVLTree::rotateRight(Packet* node) {
    if (!node || !node->left) return;  

    Packet* leftChild = node->left;
    Packet* leftRightChild = leftChild->right;

    if (node->parent != nullptr) {
        ReplaceChild(node->parent, node, leftChild);
    } else {
        root = leftChild;
        leftChild->parent = nullptr;
    }

    setChild(leftChild, "right", node);

    setChild(node, "left", leftRightChild);
}

void AVLTree::rotateLeft(Packet* node) {
    if (!node || !node->right) return;  


    Packet* rightChild = node->right;
    Packet* rightLeftChild = (rightChild ? rightChild->left : nullptr);

    if (node->parent != nullptr) {
        ReplaceChild(node->parent, node, rightChild);
    }
    else {
        root = rightChild;
        rightChild->parent = nullptr;
    }

    setChild(rightChild, "left", node);
    setChild(node, "right", rightLeftChild);
}


// rebalance

void AVLTree::rebalance(Packet* node) {
    if (!node) return;

    updateHeight(node);      

    int balance = getBalance(node); 

    if (balance == -2) {
       if (getBalance(node->right) == 1) {
          rotateRight(node->right);
       }
       return rotateLeft(node);
    }
    else if (balance == 2) {
       if (getBalance(node->left) == -1) {
          rotateLeft(node->left);
       }
       return rotateRight(node);
    }        
    return;
 }


 // find function
 Packet* AVLTree::find(Packet* node, int ip, int severity) const {
    if (!node) return nullptr;

    if (node->severity == severity && node->ip == ip)
        return node;

    if (severity < node->severity ||
        (severity == node->severity && ip < node->ip))
        return find(node->left, ip, severity);
    else
        return find(node->right, ip, severity);
}


// rule of three


void destroy(Packet* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

AVLTree::~AVLTree() {
    destroy(root);
   
}









