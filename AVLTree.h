#ifndef AVLTREE_H
#define AVLTREE_H

#include "Packet.h" 
#include <string>

class AVLTree {
public:
    AVLTree();
    ~AVLTree(); // need to implement

    bool insert(int ip, int severity, const std::string& category);
    bool remove(int ip, int severity);
    Packet* find(Packet* node, int ip, int severity) const;
    

    bool contains(Packet* node, int ip, int severity) const;
    Packet* getRoot() const { return root; }
    int countNodes (Packet* node) const;
    int sumSeverity(Packet* node) const;


private:
    Packet* root;
    void removeNode(Packet* node);

    void updateHeight(Packet* node);
    int getBalance(Packet* node);
    bool setChild(Packet* parent, const std::string& whichChild, Packet* child);
    bool ReplaceChild(Packet* parent, Packet* currentChild, Packet* newChild);
    void rotateLeft(Packet* node);
    void rotateRight(Packet* node);
    void rebalance(Packet* node);

};

#endif