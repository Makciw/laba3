#include "Header.h"

LinkedListM::LinkedListM() : listCount(0) {
    for (int i = 0; i < MAX_LISTS; i++) {
        lists[i].head = nullptr;
    }
}

LinkedListM::~LinkedListM() {
    freeL();
}

int LinkedListM::findL(const string& name) {
    for (int i = 0; i < listCount; i++)
        if (lists[i].name == name) return i;
    return -1;
}

void LinkedListM::loadLists(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Файл не открылся\n";
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        size_t colonPos = line.find(':');
        if (colonPos == string::npos) {
            cout << "Ошибка в строке: " << line << "\n";
            continue;
        }

        string name = line.substr(0, colonPos);
        string valuesPart = line.substr(colonPos + 1);

        name.erase(0, name.find_first_not_of(" \t"));
        name.erase(name.find_last_not_of(" \t") + 1);
        valuesPart.erase(0, valuesPart.find_first_not_of(" \t"));
        valuesPart.erase(valuesPart.find_last_not_of(" \t") + 1);

        createList(name);

        stringstream ss(valuesPart);
        string value;
        while (ss >> value) {
            pushTail(name, value);
        }
    }

    file.close();
}

void LinkedListM::saveLists(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Файл не открылся\n";
        return;
    }

    for (int i = 0; i < listCount; i++) {
        file << lists[i].name << " : ";
        Node* cur = lists[i].head;
        while (cur) {
            file << cur->value;
            if (cur->next) file << " ";
            cur = cur->next;
        }
        file << "\n";
    }

    file.close();
}

void LinkedListM::createList(const string& name) {
    if (findL(name) != -1) {
        cout << "Список уже существует.\n";
        return;
    }
    if (listCount >= MAX_LISTS) {
        cout << "Достигнут максимум списков.\n";
        return;
    }
    lists[listCount].name = name;
    lists[listCount].head = nullptr;
    listCount++;
}

void LinkedListM::pushHead(const string& name, const string& value) {
    int idx = findL(name);
    if (idx == -1) { cout << "Список не найден.\n"; return; }
    Node* node = new Node{ value, lists[idx].head };
    lists[idx].head = node;
}

void LinkedListM::pushTail(const string& name, const string& value) {
    int idx = findL(name);
    if (idx == -1) { cout << "Список не найден.\n"; return; }
    Node* node = new Node{ value, nullptr };
    if (!lists[idx].head) {
        lists[idx].head = node;
    }
    else {
        Node* cur = lists[idx].head;
        while (cur->next) cur = cur->next;
        cur->next = node;
    }
}

void LinkedListM::insertAfter(const string& name, const string& afterValue, const string& newValue) {
    int idx = findL(name);
    if (idx == -1) { cout << "Список не найден.\n"; return; }
    Node* cur = lists[idx].head;
    while (cur && cur->value != afterValue) cur = cur->next;
    if (!cur) { cout << "Значение не найдено.\n"; return; }
    Node* node = new Node{ newValue, cur->next };
    cur->next = node;
}

void LinkedListM::insertBefore(const string& name, const string& beforeValue, const string& newValue) {
    int idx = findL(name);
    if (idx == -1) { cout << "Список не найден.\n"; return; }
    Node* cur = lists[idx].head;
    Node* prev = nullptr;
    while (cur && cur->value != beforeValue) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur) { cout << "Значение не найдено.\n"; return; }
    Node* node = new Node{ newValue, cur };
    if (!prev) {
        lists[idx].head = node;
    }
    else {
        prev->next = node;
    }
}

void LinkedListM::removeValue(const string& name, const string& value) {
    int idx = findL(name);
    if (idx == -1) { cout << "Список не найден.\n"; return; }
    Node* cur = lists[idx].head;
    Node* prev = nullptr;
    while (cur && cur->value != value) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur) { cout << "Значение не найдено.\n"; return; }
    if (!prev) lists[idx].head = cur->next;
    else prev->next = cur->next;
    delete cur;
}

void LinkedListM::deleteHead(const string& name) {
    int idx = findL(name);
    if (idx == -1) return;
    if (!lists[idx].head) { return; }
    Node* temp = lists[idx].head;
    lists[idx].head = temp->next;
    delete temp;
}

void LinkedListM::deleteTail(const string& name) {
    int idx = findL(name);
    if (idx == -1) return;
    Node* head = lists[idx].head;
    if (!head) { return; }
    if (!head->next) {
        delete head;
        lists[idx].head = nullptr;
        return;
    }
    Node* prev = nullptr;
    Node* cur = head;
    while (cur->next) {
        prev = cur;
        cur = cur->next;
    }
    prev->next = nullptr;
    delete cur;
}

void LinkedListM::deleteBefore(const string& name, const string& value) {
    int idx = findL(name);
    if (idx == -1) return;
    Node* head = lists[idx].head;
    if (!head || !head->next) {
        return;
    }

    if (head->next->value == value) {
        Node* temp = head;
        lists[idx].head = head->next;
        delete temp;
        return;
    }

    Node* prevPrev = nullptr;
    Node* prev = head;
    Node* cur = head->next;
    while (cur->next && cur->next->value != value) {
        prevPrev = prev;
        prev = cur;
        cur = cur->next;
    }

    if (cur->next == nullptr) {
        return;
    }

    prev->next = cur->next;
    delete cur;
}

void LinkedListM::deleteAfter(const string& name, const string& value) {
    int idx = findL(name);
    if (idx == -1) return;
    Node* head = lists[idx].head;
    if (!head) { cout << "Список пуст.\n"; return; }

    Node* cur = head;
    while (cur && cur->value != value)
        cur = cur->next;

    if (!cur) { return; }
    if (!cur->next) { return; }

    Node* temp = cur->next;
    cur->next = temp->next;
    delete temp;
}

int LinkedListM::findValue(const string& name, const string& value) {
    int idx = findL(name);
    if (idx == -1) { cout << "Список не найден.\n"; return -1; }
    Node* cur = lists[idx].head;
    int pos = 0;
    while (cur) {
        if (cur->value == value) return pos;
        cur = cur->next;
        pos++;
    }
    return -1;
}

void LinkedListM::printList(const string& name) {
    int idx = findL(name);
    if (idx == -1) { cout << "Список не найден.\n"; return; }
    Node* cur = lists[idx].head;
    cout << "Список \"" << name << "\": ";
    while (cur) {
        cout << cur->value << " ";
        cur = cur->next;
    }
    cout << "\n";
}

void LinkedListM::printRev(Node* node) {
    if (!node) return;
    printRev(node->next);
    cout << node->value << " ";
}

void LinkedListM::printListRev(const string& name) {
    int idx = findL(name);
    if (idx == -1) {
        cout << "Список не найден.\n";
        return;
    }
    printRev(lists[idx].head);
    cout << "\n";
}

void LinkedListM::freeL() {
    for (int i = 0; i < listCount; i++) {
        Node* cur = lists[i].head;
        while (cur) {
            Node* tmp = cur;
            cur = cur->next;
            delete tmp;
        }
        lists[i].head = nullptr;
    }
    listCount = 0;
}

void LinkedListM::serializeText(std::ostream& out) const {
    out << listCount << "\n";
    
    for (int i = 0; i < listCount; i++) {
        out << lists[i].name << "\n";
        
        Node* cur = lists[i].head;
        int nodeCount = 0;
        while (cur) {
            nodeCount++;
            cur = cur->next;
        }
        out << nodeCount << "\n";
        
        cur = lists[i].head;
        while (cur) {
            std::string value = cur->value;
            
            for (size_t pos = 0; pos < value.length(); pos++) {
                switch (value[pos]) {
                    case '\n': value.replace(pos, 1, "\\n"); pos++; break;
                    case '\t': value.replace(pos, 1, "\\t"); pos++; break;
                    case '\r': value.replace(pos, 1, "\\r"); pos++; break;
                    case '\\': value.replace(pos, 1, "\\\\"); pos++; break;
                }
            }
            
            out << value << "\n";
            cur = cur->next;
        }
    }
}

void LinkedListM::deserializeText(std::istream& in) {
    freeL();
    
    std::string line;
    if (!std::getline(in, line)) return;
    
    int loadedCount = std::stoi(line);
    
    for (int i = 0; i < loadedCount; i++) {
        std::string name;
        if (!std::getline(in, name)) return;
        
        int nodeCount = 0;
        std::string countLine;
        if (!std::getline(in, countLine)) return;
        nodeCount = std::stoi(countLine);
        
        createList(name);
        int idx = findL(name);
        if (idx == -1) {
            for (int j = 0; j < nodeCount; j++) {
                std::getline(in, line);
            }
            continue;
        }
        
        for (int j = 0; j < nodeCount; j++) {
            std::string valueLine;
            if (!std::getline(in, valueLine)) return;
            
            std::string value;
            bool escape = false;
            
            for (char c : valueLine) {
                if (escape) {
                    switch (c) {
                        case 'n': value += '\n'; break;
                        case 't': value += '\t'; break;
                        case 'r': value += '\r'; break;
                        case '\\': value += '\\'; break;
                        default: value += c; break;
                    }
                    escape = false;
                } else if (c == '\\') {
                    escape = true;
                } else {
                    value += c;
                }
            }
            
            pushTail(name, value);
        }
    }
}

void LinkedListM::serializeBinary(std::ostream& out) const {
    out.write(reinterpret_cast<const char*>(&listCount), sizeof(listCount));
    
    for (int i = 0; i < listCount; i++) {
        size_t nameLength = lists[i].name.length();
        out.write(reinterpret_cast<const char*>(&nameLength), sizeof(nameLength));
        out.write(lists[i].name.c_str(), nameLength);
        
        Node* cur = lists[i].head;
        int nodeCount = 0;
        while (cur) {
            nodeCount++;
            cur = cur->next;
        }
        out.write(reinterpret_cast<const char*>(&nodeCount), sizeof(nodeCount));
        
        cur = lists[i].head;
        while (cur) {
            size_t valueLength = cur->value.length();
            out.write(reinterpret_cast<const char*>(&valueLength), sizeof(valueLength));
            out.write(cur->value.c_str(), valueLength);
            cur = cur->next;
        }
    }
}

void LinkedListM::deserializeBinary(std::istream& in) {
    freeL();
    
    int loadedCount = 0;
    in.read(reinterpret_cast<char*>(&loadedCount), sizeof(loadedCount));
    
    for (int i = 0; i < loadedCount; i++) {
        size_t nameLength = 0;
        in.read(reinterpret_cast<char*>(&nameLength), sizeof(nameLength));
        
        std::string name(nameLength, '\0');
        in.read(&name[0], nameLength);
        
        int nodeCount = 0;
        in.read(reinterpret_cast<char*>(&nodeCount), sizeof(nodeCount));
        
        createList(name);
        int idx = findL(name);
        if (idx == -1) {
            for (int j = 0; j < nodeCount; j++) {
                size_t valueLength = 0;
                in.read(reinterpret_cast<char*>(&valueLength), sizeof(valueLength));
                in.seekg(valueLength, std::ios::cur);
            }
            continue;
        }
        
        for (int j = 0; j < nodeCount; j++) {
            size_t valueLength = 0;
            in.read(reinterpret_cast<char*>(&valueLength), sizeof(valueLength));
            
            std::string value(valueLength, '\0');
            in.read(&value[0], valueLength);
            
            pushTail(name, value);
        }
    }
}