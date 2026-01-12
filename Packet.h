#ifndef PACKET_H
#define PACKET_H

#include <string>

struct Packet {
    int ip;
    int severity;
    std::string category;

    Packet* left;
    Packet* right;
    Packet* parent;
    int height; 

    Packet(int ipAddress, const std::string& cat, int sev);

};

#endif