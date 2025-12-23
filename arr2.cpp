#include "Header.h"

DoublyLinkedListM::DoublyLinkedListM() : listCount3(0) {
    for (int i = 0; i < MAX_LISTS; i++) {
        lists3[i].head = nullptr;
        lists3[i].tail = nullptr;
    }
}
DoublyLinkedListM::~DoublyLinkedListM() {
    freeL3();
}

int DoublyLinkedListM::findL3(const string& name) {
    for (int i = 0; i < listCount3; i++)
        if (lists3[i].name == name) return i;
    return -1;
}

void DoublyLinkedListM::loadLists3(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Файл не открылся.\n";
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

        createList3(name);

        stringstream ss(valuesPart);
        string value;
        while (ss >> value) {
            pushTail3(name, value);
        }
    }

    file.close();
}

void DoublyLinkedListM::saveLists3(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Файл не открылся.\n";
        return;
    }

    for (int i = 0; i < listCount3; i++) {
        file << lists3[i].name << " : ";
        DNode* cur = lists3[i].head;
        while (cur) {
            file << cur->value;
            if (cur->next) file << " ";
            cur = cur->next;
        }
        file << "\n";
    }

    file.close();
}

void DoublyLinkedListM::createList3(const string& name) {
    if (findL3(name) != -1) {
        cout << "Список уже существует.\n";
        return;
    }
    if (listCount3 >= MAX_LISTS) {
        cout << "Достигнут максимум списков.\n";
        return;
    }
    lists3[listCount3].name = name;
    lists3[listCount3].head = nullptr;
    lists3[listCount3].tail = nullptr;
    listCount3++;
}

void DoublyLinkedListM::pushHead3(const string& name, const string& value) {
    int idx = findL3(name);
    if (idx == -1) { cout << "Список не найден.\n"; return; }
    DNode* node = new DNode{ value, lists3[idx].head, nullptr };
    if (lists3[idx].head) lists3[idx].head->prev = node;
    lists3[idx].head = node;
    if (!lists3[idx].tail) lists3[idx].tail = node;
}

void DoublyLinkedListM::pushTail3(const string& name, const string& value) {
    int idx = findL3(name);
    if (idx == -1) { cout << "Список не найден.\n"; return; }
    DNode* node = new DNode{ value, nullptr, lists3[idx].tail };
    if (lists3[idx].tail) lists3[idx].tail->next = node;
    lists3[idx].tail = node;
    if (!lists3[idx].head) lists3[idx].head = node;
}

void DoublyLinkedListM::insertAfter3(const string& name, const string& afterValue, const string& newValue) {
    int idx = findL3(name);
    if (idx == -1) { cout << "Список не найден.\n"; return; }
    DNode* cur = lists3[idx].head;
    while (cur && cur->value != afterValue) cur = cur->next;
    if (!cur) { cout << "Значение не найдено.\n"; return; }
    DNode* node = new DNode{ newValue, cur->next, cur };
    if (cur->next) cur->next->prev = node;
    cur->next = node;
    if (lists3[idx].tail == cur) lists3[idx].tail = node;
}

void DoublyLinkedListM::insertBefore3(const string& name, const string& beforeValue, const string& newValue) {
    int idx = findL3(name);
    if (idx == -1) { cout << "Список не найден.\n"; return; }
    DNode* cur = lists3[idx].head;
    while (cur && cur->value != beforeValue) cur = cur->next;
    if (!cur) { cout << "Значение не найдено.\n"; return; }
    DNode* node = new DNode{ newValue, cur, cur->prev };
    if (cur->prev) cur->prev->next = node;
    cur->prev = node;
    if (lists3[idx].head == cur) lists3[idx].head = node;
}

void DoublyLinkedListM::removeHead3(const string& name) {
    int idx = findL3(name);
    if (idx == -1) {
        cout << "Список не найден.\n";
        return;
    }
    if (!lists3[idx].head) {
        cout << "Список пуст.\n";
        return;
    }

    DNode* temp = lists3[idx].head;
    lists3[idx].head = temp->next;
    if (lists3[idx].head)
        lists3[idx].head->prev = nullptr;
    else
        lists3[idx].tail = nullptr;

    delete temp;
    cout << "Удален первый элемент.\n";
}

void DoublyLinkedListM::removeTail3(const string& name) {
    int idx = findL3(name);
    if (idx == -1) {
        cout << "Список не найден.\n";
        return;
    }
    if (!lists3[idx].tail) {
        cout << "Список пуст.\n";
        return;
    }

    DNode* temp = lists3[idx].tail;
    lists3[idx].tail = temp->prev;
    if (lists3[idx].tail)
        lists3[idx].tail->next = nullptr;
    else
        lists3[idx].head = nullptr;

    delete temp;
    cout << "Удален последний элемент.\n";
}

void DoublyLinkedListM::removeBefore3(const string& name, const string& value) {
    int idx = findL3(name);
    if (idx == -1) {
        cout << "Список не найден.\n";
        return;
    }

    DNode* cur = lists3[idx].head;
    while (cur && cur->value != value)
        cur = cur->next;

    if (!cur) {
        cout << "Значение не найдено.\n";
        return;
    }
    if (!cur->prev) {
        cout << "Нет элемента перед данным.\n";
        return;
    }

    DNode* target = cur->prev;
    if (target->prev)
        target->prev->next = cur;
    else
        lists3[idx].head = cur;

    cur->prev = target->prev;
    delete target;
    cout << "Удален элемент перед " << value << ".\n";
}

void DoublyLinkedListM::removeValue3(const string& name, const string& value) {
    int idx = findL3(name);
    if (idx == -1) { cout << "Список не найден.\n"; return; }
    DNode* cur = lists3[idx].head;
    while (cur && cur->value != value) cur = cur->next;
    if (!cur) { cout << "Значение не найдено.\n"; return; }
    if (cur->prev) cur->prev->next = cur->next;
    else lists3[idx].head = cur->next;
    if (cur->next) cur->next->prev = cur->prev;
    else lists3[idx].tail = cur->prev;
    delete cur;
}

void DoublyLinkedListM::removeAfter3(const string& name, const string& value) {
    int idx = findL3(name);
    if (idx == -1) {
        cout << "Список не найден.\n";
        return;
    }

    DNode* cur = lists3[idx].head;
    while (cur && cur->value != value)
        cur = cur->next;

    if (!cur) {
        cout << "Значение не найдено.\n";
        return;
    }
    if (!cur->next) {
        cout << "Нет элемента после данного.\n";
        return;
    }

    DNode* target = cur->next;
    cur->next = target->next;
    if (target->next)
        target->next->prev = cur;
    else
        lists3[idx].tail = cur;

    delete target;
    cout << "Удален элемент после " << value << ".\n";
}

int DoublyLinkedListM::findValue3(const string& name, const string& value) {
    int idx = findL3(name);
    if (idx == -1) { cout << "Список не найден.\n"; return -1; }
    DNode* cur = lists3[idx].head;
    int pos = 0;
    while (cur) {
        if (cur->value == value) return pos;
        cur = cur->next;
        pos++;
    }
    return -1;
}

void DoublyLinkedListM::printList3(const string& name) {
    int idx = findL3(name);
    if (idx == -1) { cout << "Список не найден.\n"; return; }
    cout << "Список \"" << name << "\": ";
    DNode* cur = lists3[idx].head;
    while (cur) {
        cout << cur->value << " ";
        cur = cur->next;
    }
    cout << "\n";
}

void DoublyLinkedListM::printListReverse3(const string& name) {
    int idx = findL3(name);
    if (idx == -1) { cout << "Список не найден.\n"; return; }
    cout << "Список \"" << name << "\" в обратном порядке: ";
    DNode* cur = lists3[idx].tail;
    while (cur) {
        cout << cur->value << " ";
        cur = cur->prev;
    }
    cout << "\n";
}

void DoublyLinkedListM::freeL3() {
    for (int i = 0; i < listCount3; i++) {
        DNode* cur = lists3[i].head;
        while (cur) {
            DNode* tmp = cur;
            cur = cur->next;
            delete tmp;
        }
        lists3[i].head = nullptr;
        lists3[i].tail = nullptr;
    }
    listCount3 = 0;
}

void DoublyLinkedListM::serializeText(std::ostream& out) const {
    out << listCount3 << "\n";
    
    for (int i = 0; i < listCount3; i++) {
        out << lists3[i].name << "\n";
        
        int count = 0;
        DNode* cur = lists3[i].head;
        while (cur) {
            count++;
            cur = cur->next;
        }
        out << count << "\n";
        
        cur = lists3[i].head;
        while (cur) {
            string escaped = cur->value;
            for (size_t pos = 0; pos < escaped.length(); pos++) {
                if (escaped[pos] == '\n') {
                    escaped.replace(pos, 1, "\\n");
                    pos++;
                } else if (escaped[pos] == '\t') {
                    escaped.replace(pos, 1, "\\t");
                    pos++;
                } else if (escaped[pos] == '\\') {
                    escaped.replace(pos, 1, "\\\\");
                    pos++;
                }
            }
            out << escaped << "\n";
            cur = cur->next;
        }
    }
}

void DoublyLinkedListM::deserializeText(std::istream& in) {
    freeL3();
    
    in >> listCount3;
    in.ignore();
    
    for (int i = 0; i < listCount3; i++) {
        getline(in, lists3[i].name);
        
        int count;
        in >> count;
        in.ignore();
        
        lists3[i].head = nullptr;
        lists3[i].tail = nullptr;
        
        for (int j = 0; j < count; j++) {
            string line;
            getline(in, line);
            
            string unescaped;
            for (size_t pos = 0; pos < line.length(); pos++) {
                if (line[pos] == '\\' && pos + 1 < line.length()) {
                    if (line[pos + 1] == 'n') {
                        unescaped += '\n';
                        pos++;
                    } else if (line[pos + 1] == 't') {
                        unescaped += '\t';
                        pos++;
                    } else if (line[pos + 1] == '\\') {
                        unescaped += '\\';
                        pos++;
                    } else {
                        unescaped += line[pos];
                    }
                } else {
                    unescaped += line[pos];
                }
            }
            
            DNode* node = new DNode{unescaped, nullptr, lists3[i].tail};
            if (lists3[i].tail) {
                lists3[i].tail->next = node;
            } else {
                lists3[i].head = node;
            }
            lists3[i].tail = node;
        }
    }
}

void DoublyLinkedListM::serializeBinary(std::ostream& out) const {
    out.write(reinterpret_cast<const char*>(&listCount3), sizeof(listCount3));
    
    for (int i = 0; i < listCount3; i++) {
        size_t nameLen = lists3[i].name.length();
        out.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
        out.write(lists3[i].name.c_str(), nameLen);
        
        int count = 0;
        DNode* cur = lists3[i].head;
        while (cur) {
            count++;
            cur = cur->next;
        }
        out.write(reinterpret_cast<const char*>(&count), sizeof(count));
        
        cur = lists3[i].head;
        while (cur) {
            size_t valueLen = cur->value.length();
            out.write(reinterpret_cast<const char*>(&valueLen), sizeof(valueLen));
            out.write(cur->value.c_str(), valueLen);
            cur = cur->next;
        }
    }
}

void DoublyLinkedListM::deserializeBinary(std::istream& in) {
    freeL3();
    
    in.read(reinterpret_cast<char*>(&listCount3), sizeof(listCount3));
    
    for (int i = 0; i < listCount3; i++) {
        size_t nameLen;
        in.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
        char* nameBuffer = new char[nameLen + 1];
        in.read(nameBuffer, nameLen);
        nameBuffer[nameLen] = '\0';
        lists3[i].name = nameBuffer;
        delete[] nameBuffer;
        
        int count;
        in.read(reinterpret_cast<char*>(&count), sizeof(count));
        
        lists3[i].head = nullptr;
        lists3[i].tail = nullptr;
        
        for (int j = 0; j < count; j++) {
            size_t valueLen;
            in.read(reinterpret_cast<char*>(&valueLen), sizeof(valueLen));
            char* valueBuffer = new char[valueLen + 1];
            in.read(valueBuffer, valueLen);
            valueBuffer[valueLen] = '\0';
            
            DNode* node = new DNode{string(valueBuffer), nullptr, lists3[i].tail};
            delete[] valueBuffer;
            
            if (lists3[i].tail) {
                lists3[i].tail->next = node;
            } else {
                lists3[i].head = node;
            }
            lists3[i].tail = node;
        }
    }
}