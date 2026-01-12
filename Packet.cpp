#include "Packet.h" 
#include <string>


Packet::Packet(int ipAddress, const std::string& cat, int sev) {
    ip = ipAddress;
    severity = sev;
    category = cat;
    left = nullptr;
    right = nullptr;
    parent = nullptr;
    height = 0;
}