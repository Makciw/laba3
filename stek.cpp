#include "Header.h"

StackM::StackM() : stackCount(0) {
    for (int i = 0; i < MAX_STACKS; i++) {
        stacks[i].top = -1;
    }
}

int StackM::findStack(const string& name) {
    for (int i = 0; i < stackCount; i++)
        if (stacks[i].name == name) return i;
    return -1;
}

void StackM::createStack(const string& name) {
    if (findStack(name) != -1) {
        cout << "Стек уже существует.\n";
        return;
    }
    if (stackCount >= MAX_STACKS) {
        cout << "Достигнут максимум стеков.\n";
        return;
    }
    stacks[stackCount].name = name;
    stacks[stackCount].top = -1;
    stackCount++;
}

void StackM::pushStack(const string& name, int value) {
    int idx = findStack(name);
    if (idx == -1) { cout << "Стек не найден.\n"; return; }
    if (stacks[idx].top >= MAX_SIZE - 1) {
        cout << "Стек переполнен\n";
        return;
    }
    stacks[idx].data[++stacks[idx].top] = value;
}

string StackM::popStack(const string& name) {
    int idx = findStack(name);
    if (idx == -1) {
        cout << "Стек не найден.\n";
        return "";
    }
    if (stacks[idx].top < 0) {
        cout << "Стек пуст.\n";
        return "";
    }
    stacks[idx].top--;
    return to_string(stacks[idx].data[stacks[idx].top + 1]);
}

void StackM::printStack(const string& name) {
    int idx = findStack(name);
    if (idx == -1) { cout << "Стек не найден.\n"; return; }
    cout << "Стек \"" << name << "\": ";
    for (int i = 0; i <= stacks[idx].top; i++)
        cout << stacks[idx].data[i] << " ";
    cout << "\n";
}

void StackM::freeAllStacks() {
    stackCount = 0;
}

void StackM::saveS(const string& filename) {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "Файл не открылся.\n";
        return;
    }

    out << stackCount << "\n";
    for (int i = 0; i < stackCount; i++) {
        out << stacks[i].name << " " << stacks[i].top + 1 << " ";
        for (int j = 0; j <= stacks[i].top; j++)
            out << stacks[i].data[j] << " ";
        out << "\n";
    }

    out.close();
}

void StackM::loadS(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cout << "Файл не открылся.\n";
        return;
    }

    int count;
    in >> count;
    for (int i = 0; i < count; i++) {
        string name;
        int size;
        in >> name >> size;
        createStack(name);
        int idx = findStack(name);
        for (int j = 0; j < size; j++) {
            int value;
            in >> value;
            pushStack(name, value);
        }
    }

    in.close();
}

void StackM::serializeText(std::ostream& out) const {
    out << stackCount << "\n";
    
    for (int i = 0; i < stackCount; i++) {
        out << stacks[i].name << "\n";
        out << stacks[i].top << "\n";
        
        for (int j = 0; j <= stacks[i].top; j++) {
            out << stacks[i].data[j];
            if (j < stacks[i].top) out << " ";
        }
        out << "\n";
    }
}

void StackM::deserializeText(std::istream& in) {
    freeAllStacks();
    
    in >> stackCount;
    in.ignore();
    
    for (int i = 0; i < stackCount; i++) {
        getline(in, stacks[i].name);
        
        in >> stacks[i].top;
        in.ignore();
        
        for (int j = 0; j <= stacks[i].top; j++) {
            int value;
            in >> value;
            stacks[i].data[j] = value;
        }
        in.ignore();
    }
}

void StackM::serializeBinary(std::ostream& out) const {
    out.write(reinterpret_cast<const char*>(&stackCount), sizeof(stackCount));
    
    for (int i = 0; i < stackCount; i++) {
        size_t nameLen = stacks[i].name.length();
        out.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
        out.write(stacks[i].name.c_str(), nameLen);
        
        out.write(reinterpret_cast<const char*>(&stacks[i].top), sizeof(stacks[i].top));
        
        int size = stacks[i].top + 1;
        for (int j = 0; j < size; j++) {
            out.write(reinterpret_cast<const char*>(&stacks[i].data[j]), sizeof(int));
        }
    }
}

void StackM::deserializeBinary(std::istream& in) {
    freeAllStacks();
    
    in.read(reinterpret_cast<char*>(&stackCount), sizeof(stackCount));
    
    for (int i = 0; i < stackCount; i++) {
        size_t nameLen;
        in.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
        char* nameBuffer = new char[nameLen + 1];
        in.read(nameBuffer, nameLen);
        nameBuffer[nameLen] = '\0';
        stacks[i].name = nameBuffer;
        delete[] nameBuffer;
        
        in.read(reinterpret_cast<char*>(&stacks[i].top), sizeof(stacks[i].top));
        
        int size = stacks[i].top + 1;
        for (int j = 0; j < size; j++) {
            int value;
            in.read(reinterpret_cast<char*>(&value), sizeof(int));
            stacks[i].data[j] = value;
        }
    }
}