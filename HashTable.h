#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <string>
#include <vector>
#include "Packet.h"   
#include "AVLTree.h"


struct hashBucket {
    std::string category;
    AVLTree tree;
    bool used;

    hashBucket() {
        category = "";
        used = false;
    }
};


class HashTable {
    public:
        HashTable(size_t tableSize = 100);

        bool insertPacket(int ip, int severity, const std::string& category);
        bool removePacket(int ip, const std::string& category);

        void displayAll() const;
        void ipSearch(int ip) const;
        bool findByIp(Packet* node, int ip) const;

        void rangeSearch(std::string category) const;

        void countPackets() const;
        int sumSeverity(Packet* node);
        int sumNodes(Packet* node);
        void averageSeverityRange(const std::string& cat);
        void collectByIP(Packet* node, int ip, std::vector<Packet*>& matches) const;

        


    private:
        std::vector<hashBucket> table;
        int totalPackets;
        int severitySum = 0;
        int totalNodes = 0;
        int hashCategory(const std::string& cat) const;
        int findIndex(const std::string& cat) const;
        int findOrCreateIndex(const std::string& cat);
};

void printInOrderDesc(Packet* node);

#endif
    