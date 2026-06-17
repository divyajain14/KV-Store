#include <iostream>
#include <unordered_map>
#include <list>
#include <ctime>
using namespace std;

int CAPACITY = 100;
unordered_map<string, string> store;
unordered_map<string, long long> expiry;
list<string> recentOrder;

void updateRecent(string key) {
    recentOrder.remove(key);
    recentOrder.push_front(key);
}

void evictIfFull() {
    if ((int)store.size() >= CAPACITY && !recentOrder.empty()) {
        string lru = recentOrder.back();
        recentOrder.pop_back();
        store.erase(lru);
        expiry.erase(lru);
        cout << "[LRU Evicted]: " << lru << endl;
    }
}

void set(string key, string value) {
    if (!store.count(key)) evictIfFull();
    store[key] = value;
    expiry.erase(key);
    updateRecent(key);
    cout << "OK" << endl;
}

void setWithTTL(string key, string value, int seconds) {
    if (!store.count(key)) evictIfFull();
    store[key] = value;
    expiry[key] = time(0) + seconds;
    updateRecent(key);
    cout << "OK (expires in " << seconds << "s)" << endl;
}

string get(string key) {
    if (!store.count(key)) return "NULL";
    if (expiry.count(key) && time(0) > expiry[key]) {
        store.erase(key);
        expiry.erase(key);
        recentOrder.remove(key);
        return "EXPIRED";
    }
    updateRecent(key);
    return store[key];
}

void del(string key) {
    store.erase(key);
    expiry.erase(key);
    recentOrder.remove(key);
    cout << "DELETED" << endl;
}

int main() {
    cout << "=== Mini Redis - KV Store ===" << endl;
    cout << "Commands: SET key value" << endl;
    cout << "          GET key" << endl;
    cout << "          DEL key" << endl;
    cout << "          SETEX key seconds value" << endl;
    cout << "          EXIT" << endl;
    cout << "==============================" << endl;

    string command, key, value;
    int seconds;

    while (true) {
        cout << "> ";
        cin >> command;

        if (command == "SET") {
            cin >> key >> value;
            set(key, value);
        }
        else if (command == "GET") {
            cin >> key;
            cout << get(key) << endl;
        }
        else if (command == "DEL") {
            cin >> key;
            del(key);
        }
        else if (command == "SETEX") {
            cin >> key >> seconds >> value;
            setWithTTL(key, value, seconds);
        }
        else if (command == "EXIT") {
            break;
        }
        else {
            cout << "UNKNOWN COMMAND" << endl;
        }
    }
    return 0;
}