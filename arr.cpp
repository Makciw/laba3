#include "Header.h"

ArrayM::ArrayM() : arrayCount(0) {
    for (int i = 0; i < MAX_ARRAYS; i++) {
        arrays[i].data = nullptr;
        arrays[i].size = 0;
        arrays[i].capacity = 0;
    }
}

ArrayM::~ArrayM() {
    freeAllArrays();
}

int ArrayM::findArray(const string& name) {
    for (int i = 0; i < arrayCount; i++) {
        if (arrays[i].name == name)
            return i;
    }
    return -1;
}

void ArrayM::loadArraysFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Файл не открылся" << "\n";
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        size_t colonPos = line.find(':');
        if (colonPos == string::npos) {
            cout << "Ошибка в строке " << line << "\n";
            continue;
        }

        string name = line.substr(0, colonPos);
        string valuesPart = line.substr(colonPos + 1);

        name.erase(0, name.find_first_not_of(" \t"));
        name.erase(name.find_last_not_of(" \t") + 1);
        valuesPart.erase(0, valuesPart.find_first_not_of(" \t"));
        valuesPart.erase(valuesPart.find_last_not_of(" \t") + 1);

        createArray(name, 4);

        stringstream ss(valuesPart);
        string value;
        while (ss >> value) {
            pushBack(name, value);
        }
    }

    file.close();
}

void ArrayM::saveArraysToFile(const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Файл не открылся" << "\n";
        return;
    }

    for (int i = 0; i < arrayCount; i++) {
        file << arrays[i].name << " : ";
        for (int j = 0; j < arrays[i].size; j++) {
            file << arrays[i].data[j];
            if (j < arrays[i].size - 1)
                file << " ";
        }
        file << "\n";
    }

    file.close();
}

void ArrayM::createArray(const string& name, int initialCapacity) {
    if (findArray(name) != -1) {
        cout << "Массив с таким именем уже существует \n";
        return;
    }
    if (arrayCount >= MAX_ARRAYS) {
        cout << "Достигнут максимум массивов.\n";
        return;
    }
    arrays[arrayCount].name = name;
    arrays[arrayCount].size = 0;
    arrays[arrayCount].capacity = initialCapacity;
    arrays[arrayCount].data = new string[initialCapacity];
    arrayCount++;
    cout << "Массив создан.\n";
}

void ArrayM::pushBack(const string& name, const string& value) {
    int idx = findArray(name);
    if (idx == -1) { cout << "Массив не найден.\n"; return; }

    if (arrays[idx].size >= arrays[idx].capacity) {
        int newCap = arrays[idx].capacity * 2;
        string* newData = new string[newCap];
        for (int i = 0; i < arrays[idx].size; i++)
            newData[i] = arrays[idx].data[i];
        delete[] arrays[idx].data;
        arrays[idx].data = newData;
        arrays[idx].capacity = newCap;
    }

    arrays[idx].data[arrays[idx].size++] = value;
}

void ArrayM::insertArray(const string& name, int index, const string& value) {
    int idx = findArray(name);
    if (idx == -1 || index < 0 || index > arrays[idx].size) {
        cout << "Некорректный индекс или массив.\n";
        return;
    }

    if (arrays[idx].size >= arrays[idx].capacity) {
        int newCap = arrays[idx].capacity * 2;
        string* newData = new string[newCap];
        for (int i = 0; i < arrays[idx].size; i++)
            newData[i] = arrays[idx].data[i];
        delete[] arrays[idx].data;
        arrays[idx].data = newData;
        arrays[idx].capacity = newCap;
    }

    for (int i = arrays[idx].size; i > index; i--)
        arrays[idx].data[i] = arrays[idx].data[i - 1];

    arrays[idx].data[index] = value;
    arrays[idx].size++;
}

string ArrayM::getArray(const string& name, int index) {
    int idx = findArray(name);
    if (idx == -1 || index < 0 || index >= arrays[idx].size) {
        cout << "Некорректный индекс или массив.\n";
        return "";
    }
    return arrays[idx].data[index];
}

void ArrayM::setArray(const string& name, int index, const string& value) {
    int idx = findArray(name);
    if (idx == -1 || index < 0 || index >= arrays[idx].size) {
        cout << "Некорректный индекс или массив.\n";
        return;
    }
    arrays[idx].data[index] = value;
}

void ArrayM::removeArray(const string& name, int index) {
    int idx = findArray(name);
    if (idx == -1 || index < 0 || index >= arrays[idx].size) {
        cout << "Некорректный индекс или массив.\n";
        return;
    }
    for (int i = index; i < arrays[idx].size - 1; i++)
        arrays[idx].data[i] = arrays[idx].data[i + 1];
    arrays[idx].size--;
}

int ArrayM::lengthArray(const string& name) {
    int idx = findArray(name);
    if (idx == -1) {
        cout << "Массив с таким именем не найден \n";
        return -1;
    }
    return arrays[idx].size;
}

void ArrayM::printArray(const string& name) {
    int idx = findArray(name);
    if (idx == -1) {
        cout << "Массив с таким именем не найден \n";
        return;
    }
    cout << "Массив \"" << name << "\": ";
    for (int i = 0; i < arrays[idx].size; i++)
        cout << arrays[idx].data[i] << " ";
    cout << "\n";
}

void ArrayM::freeAllArrays() {
    for (int i = 0; i < arrayCount; i++) {
        delete[] arrays[i].data;
        arrays[i].data = nullptr;
        arrays[i].size = 0;
        arrays[i].capacity = 0;
    }
    arrayCount = 0;
}

void ArrayM::serializeText(std::ostream& out) const {
    out << arrayCount << "\n";
    
    for (int i = 0; i < arrayCount; i++) {
        out << arrays[i].name << "\n";
        
        out << arrays[i].size << " " << arrays[i].capacity << "\n";
        
        for (int j = 0; j < arrays[i].size; j++) {
            std::string value = arrays[i].data[j];
            
            for (size_t pos = 0; pos < value.length(); pos++) {
                switch (value[pos]) {
                    case '\n': value.replace(pos, 1, "\\n"); pos++; break;
                    case '\t': value.replace(pos, 1, "\\t"); pos++; break;
                    case '\r': value.replace(pos, 1, "\\r"); pos++; break;
                    case '\\': value.replace(pos, 1, "\\\\"); pos++; break;
                }
            }
            
            out << value;
            if (j < arrays[i].size - 1) {
                out << " ";
            }
        }
        out << "\n";
    }
}

void ArrayM::deserializeText(std::istream& in) {
    freeAllArrays();
    
    std::string line;
    if (!std::getline(in, line)) return;
    
    int loadedCount = std::stoi(line);
    
    for (int i = 0; i < loadedCount; i++) {
        std::string name;
        if (!std::getline(in, name)) return;
        
        int size = 0, capacity = 0;
        in >> size >> capacity;
        in.ignore();
        
        createArray(name, capacity);
        int idx = findArray(name);
        if (idx == -1) {
            std::getline(in, line);
            continue;
        }
        
        std::string dataLine;
        if (!std::getline(in, dataLine)) return;
        
        std::string currentValue;
        bool escape = false;
        int loadedElements = 0;
        
        for (char c : dataLine) {
            if (escape) {
                switch (c) {
                    case 'n': currentValue += '\n'; break;
                    case 't': currentValue += '\t'; break;
                    case 'r': currentValue += '\r'; break;
                    case '\\': currentValue += '\\'; break;
                    default: currentValue += c; break;
                }
                escape = false;
            } else if (c == '\\') {
                escape = true;
            } else if (c == ' ' && loadedElements < size - 1) {
                if (loadedElements < arrays[idx].capacity) {
                    arrays[idx].data[loadedElements] = currentValue;
                    arrays[idx].size++;
                    loadedElements++;
                }
                currentValue.clear();
            } else {
                currentValue += c;
            }
        }
        
        if (!currentValue.empty() && loadedElements < arrays[idx].capacity) {
            arrays[idx].data[loadedElements] = currentValue;
            arrays[idx].size++;
        }
    }
}

void ArrayM::serializeBinary(std::ostream& out) const {
    out.write(reinterpret_cast<const char*>(&arrayCount), sizeof(arrayCount));
    
    for (int i = 0; i < arrayCount; i++) {
        size_t nameLength = arrays[i].name.length();
        out.write(reinterpret_cast<const char*>(&nameLength), sizeof(nameLength));
        out.write(arrays[i].name.c_str(), nameLength);
        
        out.write(reinterpret_cast<const char*>(&arrays[i].size), sizeof(arrays[i].size));
        out.write(reinterpret_cast<const char*>(&arrays[i].capacity), sizeof(arrays[i].capacity));
        
        for (int j = 0; j < arrays[i].size; j++) {
            size_t valueLength = arrays[i].data[j].length();
            out.write(reinterpret_cast<const char*>(&valueLength), sizeof(valueLength));
            out.write(arrays[i].data[j].c_str(), valueLength);
        }
    }
}

void ArrayM::deserializeBinary(std::istream& in) {
    freeAllArrays();
    
    int loadedCount = 0;
    in.read(reinterpret_cast<char*>(&loadedCount), sizeof(loadedCount));
    
    for (int i = 0; i < loadedCount; i++) {
        size_t nameLength = 0;
        in.read(reinterpret_cast<char*>(&nameLength), sizeof(nameLength));
        
        std::string name(nameLength, '\0');
        in.read(&name[0], nameLength);
        
        int size = 0, capacity = 0;
        in.read(reinterpret_cast<char*>(&size), sizeof(size));
        in.read(reinterpret_cast<char*>(&capacity), sizeof(capacity));
        
        createArray(name, capacity);
        int idx = findArray(name);
        if (idx == -1) {
            for (int j = 0; j < size; j++) {
                size_t valueLength = 0;
                in.read(reinterpret_cast<char*>(&valueLength), sizeof(valueLength));
                in.seekg(valueLength, std::ios::cur); // Пропускаем значение
            }
            continue;
        }
        
        for (int j = 0; j < size; j++) {
            size_t valueLength = 0;
            in.read(reinterpret_cast<char*>(&valueLength), sizeof(valueLength));
            
            std::string value(valueLength, '\0');
            in.read(&value[0], valueLength);
            
            if (j < arrays[idx].capacity) {
                arrays[idx].data[j] = value;
                arrays[idx].size++;
            }
        }
    }
}