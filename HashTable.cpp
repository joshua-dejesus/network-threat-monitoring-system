#include "HashTable.h"
#include <iostream>
using namespace std;

HashTable::HashTable(size_t tableSize) {
    table = std::vector<hashBucket>(tableSize);
    totalPackets = 0;
}

int HashTable::hashCategory(const std::string& cat) const {
    unsigned long h = 0;
    for (char c : cat) {
        h = h * 131 + (unsigned char)c;
    }
    return (int)(h % table.size());
}



int HashTable::findIndex(const std::string& cat) const {
    int idx = hashCategory(cat);
    int start = idx;

    while (table[idx].used) {
        if (table[idx].category == cat) return idx;
        idx = (idx + 1) % table.size();
        if (idx == start) break;
    }
    return -1;
}

// linear probing
int HashTable::findOrCreateIndex(const std::string& cat) {
    int idx = hashCategory(cat);
    int start = idx;

    while (true) {
        if (!table[idx].used) {
            table[idx].used = true;
            table[idx].category = cat;
            return idx;
        }
        if (table[idx].category == cat) return idx;
    
        idx = (idx + 1) % table.size();
        if (idx == start) return -1;
    }
}

// insert using AVLTree insert
bool HashTable::insertPacket(int ip, int severity, const std::string& category) {
    int idx = findOrCreateIndex(category);
    if (idx == -1) return false;

    std::vector<Packet*> matches;
    collectByIP(table[idx].tree.getRoot(), ip, matches);

    if (!matches.empty()) {
        return false; 
    }

    bool inserted = table[idx].tree.insert(ip, severity, category);

    if (inserted) {
        totalPackets++;
        std::cout << "Inserted " << ip << " " << severity << " " << category << "\n";
    }

    return inserted;
}

// remove packet
bool HashTable::removePacket(int ip, const std::string& category) {
    int idx = findIndex(category);
    if (idx == -1) {
        std::cout << "Packet " << ip << " not found.\n";
        return false;
    }

    std::vector<Packet*> matches;
    collectByIP(table[idx].tree.getRoot(), ip, matches); 

    if (matches.empty()) {
        std::cout << "Packet " << ip << " not found.\n";
        return false;
    }

    int severity = matches[0]->severity;

    bool removed = table[idx].tree.remove(ip, severity);

    if (removed) {
        totalPackets--;
        std::cout << "Removed " << ip << ".\n";
        return true;
    }

    std::cout << "Packet " << ip << " not found.\n";
    return false;
}

// printing and display functions
void HashTable::displayAll() const {
    for (size_t i = 0; i < table.size(); i++) {
        const hashBucket& bucket = table[i];   

        if (!bucket.used) {
            continue;
        }

        printInOrderDesc(bucket.tree.getRoot());
    }
}




// all helpers for printing
void printInOrderDesc(Packet* node) {
    if (!node) return;
    printInOrderDesc(node->right);

    std::cout << node->ip << " " << node->severity << " " << node->category << "\n";

    printInOrderDesc(node->left);
}




// return total number of packets
void HashTable::countPackets() const {
    cout << totalPackets << " total packets.\n";
}


bool HashTable::findByIp(Packet* node, int ip) const {
    if (!node) return false;
    
    bool found = false;

    if (findByIp(node->left, ip)) {
        found = true;
    }
    
    if (node->ip == ip) {
        cout << node->ip << " " << node->severity << " " << node-> category << "\n";
        found = true;
    }
    if (findByIp(node->right, ip)) {
        found = true;
    }
    return found;
} 


void HashTable::ipSearch(int ip) const {

    bool found = false;

    for (size_t i = 0; i < table.size(); i++) {
        const hashBucket& curBucket = table[i];
        if(!curBucket.used) {
            continue;
        }

        if (findByIp(curBucket.tree.getRoot(), ip)) {
            found = true;
        }
    }

    if (!found) {
        cout << "Packet " << ip << " not found\n";
    }
}
        

void HashTable::rangeSearch(std::string category) const {
    int catIndex = findIndex(category);
    if (catIndex == -1) return;
    const hashBucket& bucket = table[catIndex];
    printInOrderDesc(bucket.tree.getRoot());
    
}

void HashTable::averageSeverityRange(const std::string& cat) {
    int catIndex = findIndex(cat);
    if (catIndex == -1) {
        std::cout << "Category not found." << std::endl;
    }
    severitySum = 0;
    totalNodes = 0;
    hashBucket& bucket = table[catIndex];
    Packet* node = bucket.tree.getRoot();
    double totalNodeCount = sumNodes(node);
    double sumOfSeverities = sumSeverity(node);
    double averageSeverity = sumOfSeverities/totalNodeCount;
    std::cout << "Average " << cat << " severity: " << averageSeverity << std::endl;

}

int HashTable::sumSeverity(Packet* node)  {
    if (node != nullptr) {
        sumSeverity(node->left);
        severitySum += node->severity;
        sumSeverity(node->right);
    }
    return severitySum;
}

int HashTable::sumNodes(Packet* node)  {
    if (node != nullptr) {
        sumNodes(node->left);
        totalNodes += 1;
        sumNodes(node->right);
    }
    return totalNodes;
}

void HashTable::collectByIP(Packet* node, int ip, std::vector<Packet*>& matches) const {
    if (node == NULL) {
        return;
    }   
    collectByIP(node->left, ip, matches);

    if (node->ip == ip) {
        matches.push_back(node);
    }

    collectByIP(node->right, ip, matches);
}


