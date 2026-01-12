#include <string>
#include <iostream>
#include "HashTable.h"
using namespace std;

int main() {
    bool ended = false;
    HashTable table;

    int ip;
    int severity;
    string category;

    while (!ended) {
        string cmd;
        cin >> cmd;

        if (cmd == "INSERT") {
            cin >> ip >> severity >> category;
            table.insertPacket(ip, severity, category);
        }
        else if (cmd == "DISPLAY") {
            table.displayAll();
        }
        else if (cmd == "IP_SEARCH") {
            cin >> ip;
            table.ipSearch(ip);
        }
        else if (cmd == "RANGE_SEARCH") {
            cin >> category;
            table.rangeSearch(category);
        }
        else if (cmd == "REMOVE") {
            cin >> ip >> category;
            table.removePacket(ip, category);
        }
        else if (cmd == "COUNT") {
            table.countPackets();
        }
        else if (cmd == "SEVERITY") {
            cin >> category;
            table.averageSeverityRange(category);
        }
        else if (cmd == "END") {
            ended = true;
        }
    }
    return 0;
}
