#include "Header.h"

QueueM::QueueM() : queueCount(0) {
    for (int i = 0; i < MAX_QUEUES; i++) {
        queues[i].front = 0;
        queues[i].rear = -1;
        queues[i].size = 0;
    }
}

int QueueM::findQueue(const string& name) {
    for (int i = 0; i < queueCount; i++)
        if (queues[i].name == name) return i;
    return -1;
}

void QueueM::createQueue(const string& name) {
    if (findQueue(name) != -1) {
        cout << "Очередь уже существует.\n";
        return;
    }
    if (queueCount >= MAX_QUEUES) {
        cout << "Достигнут максимум очередей.\n";
        return;
    }
    queues[queueCount].name = name;
    queues[queueCount].front = 0;
    queues[queueCount].rear = -1;
    queues[queueCount].size = 0;
    queueCount++;
}

void QueueM::pushQueue(const string& name, int value) {
    int idx = findQueue(name);
    if (idx == -1) { cout << "Очередь не найдена.\n"; return; }
    if (queues[idx].size >= MAX_SIZE) { cout << "Очередь переполнена.\n"; return; }
    queues[idx].rear = (queues[idx].rear + 1) % MAX_SIZE;
    queues[idx].data[queues[idx].rear] = value;
    queues[idx].size++;
}

string QueueM::popQueue(const string& name) {
    int idx = findQueue(name);
    if (idx == -1) {
        cout << "Очередь не найдена.\n";
        return "";
    }
    if (queues[idx].size == 0) {
        cout << "Очередь пуста.\n";
        return "";
    }
    int value = queues[idx].data[queues[idx].front];
    queues[idx].front = (queues[idx].front + 1) % MAX_SIZE;
    queues[idx].size--;
    return to_string(value);
}

void QueueM::printQueue(const string& name) {
    int idx = findQueue(name);
    if (idx == -1) { cout << "Очередь не найдена.\n"; return; }
    cout << "Очередь \"" << name << "\": ";
    for (int i = 0; i < queues[idx].size; i++) {
        int index = (queues[idx].front + i) % MAX_SIZE;
        cout << queues[idx].data[index] << " ";
    }
    cout << "\n";
}

void QueueM::freeAllQueues() {
    queueCount = 0;
}

void QueueM::saveQ(const string& filename) {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "Файл не открылся.\n";
        return;
    }

    out << queueCount << "\n";
    for (int i = 0; i < queueCount; i++) {
        out << queues[i].name << " " << queues[i].size << " ";
        for (int j = 0; j < queues[i].size; j++) {
            int index = (queues[i].front + j) % MAX_SIZE;
            out << queues[i].data[index] << " ";
        }
        out << "\n";
    }

    out.close();
}

void QueueM::loadQ(const string& filename) {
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
        createQueue(name);
        int idx = findQueue(name);
        for (int j = 0; j < size; j++) {
            int value;
            in >> value;
            pushQueue(name, value);
        }
    }

    in.close();
}

void QueueM::serializeText(std::ostream& out) const {
    out << queueCount << "\n";
    
    for (int i = 0; i < queueCount; i++) {
        out << queues[i].name << "\n";
        out << queues[i].size << " " << queues[i].front << " " << queues[i].rear << "\n";
        
        for (int j = 0; j < queues[i].size; j++) {
            int index = (queues[i].front + j) % MAX_SIZE;
            out << queues[i].data[index];
            if (j < queues[i].size - 1) out << " ";
        }
        out << "\n";
    }
}

void QueueM::deserializeText(std::istream& in) {
    freeAllQueues();
    
    in >> queueCount;
    in.ignore();
    
    for (int i = 0; i < queueCount; i++) {
        getline(in, queues[i].name);
        
        in >> queues[i].size >> queues[i].front >> queues[i].rear;
        in.ignore();
        
        for (int j = 0; j < queues[i].size; j++) {
            int value;
            in >> value;
            
            int index;
            if (queues[i].front + j < MAX_SIZE) {
                index = queues[i].front + j;
            } else {
                index = (queues[i].front + j) % MAX_SIZE;
            }
            
            queues[i].data[index] = value;
        }
        in.ignore();
    }
}

void QueueM::serializeBinary(std::ostream& out) const {
    out.write(reinterpret_cast<const char*>(&queueCount), sizeof(queueCount));
    
    for (int i = 0; i < queueCount; i++) {
        size_t nameLen = queues[i].name.length();
        out.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
        out.write(queues[i].name.c_str(), nameLen);
        
        out.write(reinterpret_cast<const char*>(&queues[i].size), sizeof(queues[i].size));
        out.write(reinterpret_cast<const char*>(&queues[i].front), sizeof(queues[i].front));
        out.write(reinterpret_cast<const char*>(&queues[i].rear), sizeof(queues[i].rear));
        
        for (int j = 0; j < queues[i].size; j++) {
            int index = (queues[i].front + j) % MAX_SIZE;
            out.write(reinterpret_cast<const char*>(&queues[i].data[index]), sizeof(int));
        }
    }
}

void QueueM::deserializeBinary(std::istream& in) {
    freeAllQueues();
    
    in.read(reinterpret_cast<char*>(&queueCount), sizeof(queueCount));
    
    for (int i = 0; i < queueCount; i++) {
        size_t nameLen;
        in.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
        char* nameBuffer = new char[nameLen + 1];
        in.read(nameBuffer, nameLen);
        nameBuffer[nameLen] = '\0';
        queues[i].name = nameBuffer;
        delete[] nameBuffer;
        
        in.read(reinterpret_cast<char*>(&queues[i].size), sizeof(queues[i].size));
        in.read(reinterpret_cast<char*>(&queues[i].front), sizeof(queues[i].front));
        in.read(reinterpret_cast<char*>(&queues[i].rear), sizeof(queues[i].rear));
        
        for (int j = 0; j < queues[i].size; j++) {
            int value;
            in.read(reinterpret_cast<char*>(&value), sizeof(int));
            
            int index;
            if (queues[i].front + j < MAX_SIZE) {
                index = queues[i].front + j;
            } else {
                index = (queues[i].front + j) % MAX_SIZE;
            }
            
            queues[i].data[index] = value;
        }
    }
}