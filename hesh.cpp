#include "Header.h"
#include <iostream>
#include <vector>
#include <list>
#include <string>
using namespace std;

HashTable::HashTable(int initialCapacity) : capacity(initialCapacity), size(0) {
    table.resize(capacity);
}

HashTable::~HashTable() {
    cout << "HashTable уничтожена.\n";
}

int HashTable::hashFunction(const string& key) const {
    unsigned long hash = 0;
    for (char c : key) {
        hash = (hash * 31 + c) % capacity;
    }
    return static_cast<int>(hash);
}

void HashTable::rehash() {
    int newCapacity = capacity * 2;
    vector<list<HashNode>> newTable(newCapacity);

    for (int i = 0; i < capacity; i++) {
        for (const auto& node : table[i]) {
            unsigned long hash = 0;
            for (char c : node.key) hash = (hash * 31 + c) % newCapacity;
            int newIndex = static_cast<int>(hash);
            newTable[newIndex].push_back(node);
        }
    }

    table = move(newTable);
    capacity = newCapacity;
}

void HashTable::insert(const string& key, const string& value) {
    if (static_cast<double>(size) / capacity > 0.7) {
        rehash();
    }

    int index = hashFunction(key);

    for (auto& node : table[index]) {
        if (node.key == key) {
            node.value = value; // обновление существующего
            return;
        }
    }

    table[index].emplace_back(key, value);
    size++;
}

bool HashTable::remove(const string& key) {
    int index = hashFunction(key);

    auto& bucket = table[index];
    for (auto it = bucket.begin(); it != bucket.end(); ++it) {
        if (it->key == key) {
            bucket.erase(it);
            size--;
            return true;
        }
    }

    return false;
}

bool HashTable::search(const string& key, string& value) const {
    int index = hashFunction(key);

    for (const auto& node : table[index]) {
        if (node.key == key) {
            value = node.value;
            return true;
        }
    }

    return false;
}

bool HashTable::isEmpty() const {
    return size == 0;
}

int HashTable::getSize() const {
    return size;
}

int HashTable::getCapacity() const {
    return capacity;
}

void HashTable::print() const {
    cout << "HashTable (size: " << size << ", capacity: " << capacity << "):\n";
    for (int i = 0; i < capacity; i++) {
        if (!table[i].empty()) {
            cout << "Bucket " << i << ": ";
            for (const auto& node : table[i]) {
                cout << "[" << node.key << ":" << node.value << "] ";
            }
            cout << "\n";
        }
    }
}

void HashTable::serializeText(ostream& out) const {
    out << size << "\n" << capacity << "\n";
    for (int i = 0; i < capacity; i++) {
        for (const auto& node : table[i]) {
            string keyEsc = node.key;
            string valEsc = node.value;

            for (size_t j = 0; j < keyEsc.length(); j++) {
                if (keyEsc[j] == '\n') { keyEsc.replace(j, 1, "\\n"); j++; }
                else if (keyEsc[j] == '\t') { keyEsc.replace(j, 1, "\\t"); j++; }
                else if (keyEsc[j] == '\\') { keyEsc.replace(j, 1, "\\\\"); j++; }
            }
            for (size_t j = 0; j < valEsc.length(); j++) {
                if (valEsc[j] == '\n') { valEsc.replace(j, 1, "\\n"); j++; }
                else if (valEsc[j] == '\t') { valEsc.replace(j, 1, "\\t"); j++; }
                else if (valEsc[j] == '\\') { valEsc.replace(j, 1, "\\\\"); j++; }
            }

            out << keyEsc << "\t" << valEsc << "\n";
        }
    }
}

void HashTable::deserializeText(istream& in) {
    table.clear();
    size = 0;

    in >> size >> capacity;
    in.ignore();
    table.resize(capacity);

    for (int i = 0; i < size; i++) {
        string line;
        getline(in, line);
        size_t tabPos = line.find('\t');
        if (tabPos == string::npos) continue;

        string keyEsc = line.substr(0, tabPos);
        string valEsc = line.substr(tabPos + 1);
        string key, value;

        for (size_t j = 0; j < keyEsc.length(); j++) {
            if (keyEsc[j] == '\\' && j + 1 < keyEsc.length()) {
                if (keyEsc[j + 1] == 'n') { key += '\n'; j++; }
                else if (keyEsc[j + 1] == 't') { key += '\t'; j++; }
                else if (keyEsc[j + 1] == '\\') { key += '\\'; j++; }
                else key += keyEsc[j];
            } else key += keyEsc[j];
        }

        for (size_t j = 0; j < valEsc.length(); j++) {
            if (valEsc[j] == '\\' && j + 1 < valEsc.length()) {
                if (valEsc[j + 1] == 'n') { value += '\n'; j++; }
                else if (valEsc[j + 1] == 't') { value += '\t'; j++; }
                else if (valEsc[j + 1] == '\\') { value += '\\'; j++; }
                else value += valEsc[j];
            } else value += valEsc[j];
        }

        insert(key, value);
    }
}

void HashTable::serializeBinary(ostream& out) const {
    out.write(reinterpret_cast<const char*>(&size), sizeof(size));
    out.write(reinterpret_cast<const char*>(&capacity), sizeof(capacity));
    for (int i = 0; i < capacity; i++) {
        for (const auto& node : table[i]) {
            size_t keyLen = node.key.size();
            out.write(reinterpret_cast<const char*>(&keyLen), sizeof(keyLen));
            out.write(node.key.c_str(), keyLen);

            size_t valLen = node.value.size();
            out.write(reinterpret_cast<const char*>(&valLen), sizeof(valLen));
            out.write(node.value.c_str(), valLen);
        }
    }
}

void HashTable::deserializeBinary(istream& in) {
    table.clear();
    int actualSize = 0;
    in.read(reinterpret_cast<char*>(&size), sizeof(size));
    in.read(reinterpret_cast<char*>(&capacity), sizeof(capacity));
    table.resize(capacity);

    for (int i = 0; i < size; i++) {
        size_t keyLen;
        in.read(reinterpret_cast<char*>(&keyLen), sizeof(keyLen));
        char* keyBuffer = new char[keyLen + 1];
        in.read(keyBuffer, keyLen);
        keyBuffer[keyLen] = '\0';
        string key = keyBuffer;
        delete[] keyBuffer;

        size_t valLen;
        in.read(reinterpret_cast<char*>(&valLen), sizeof(valLen));
        char* valBuffer = new char[valLen + 1];
        in.read(valBuffer, valLen);
        valBuffer[valLen] = '\0';
        string value = valBuffer;
        delete[] valBuffer;

        int index = hashFunction(key);
        table[index].emplace_back(key, value);
        actualSize++;
    }

    size = actualSize;
}
