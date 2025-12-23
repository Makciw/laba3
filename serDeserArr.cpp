#include "Header.h"

int main() {
    std::cout << "=== Создание исходного менеджера массивов ===" << std::endl;
    
    ArrayM original;
    
    original.createArray("numbers", 5);
    original.pushBack("numbers", "10");
    original.pushBack("numbers", "20");
    original.pushBack("numbers", "30");
    
    original.createArray("texts", 3);
    original.pushBack("texts", "Hello");
    original.pushBack("texts", "World\nwith\nnewlines");
    original.pushBack("texts", "Tab\there");
    
    original.createArray("empty", 2);
    original.pushBack("empty", "");
    
    std::cout << "\nИсходные массивы:\n";
    original.printArray("numbers");
    original.printArray("texts");
    original.printArray("empty");
    
    std::cout << "\n=== ТЕКСТОВАЯ сериализация ===" << std::endl;
    
    std::ofstream text_out("array_data.txt");
    if (text_out.is_open()) {
        original.serializeText(text_out);
        text_out.close();
        std::cout << "Массивы сериализованы в 'array_data.txt'" << std::endl;
    } else {
        std::cerr << "Ошибка открытия файла для записи!" << std::endl;
        return 1;
    }
    
    ArrayM text_deserialized;
    std::ifstream text_in("array_data.txt");
    if (text_in.is_open()) {
        text_deserialized.deserializeText(text_in);
        text_in.close();
        std::cout << "Массивы десериализованы из 'array_data.txt'" << std::endl;
    } else {
        std::cerr << "Ошибка открытия файла для чтения!" << std::endl;
        return 1;
    }
    
    std::cout << "\nДесериализованные массивы (текстовый формат):\n";
    text_deserialized.printArray("numbers");
    text_deserialized.printArray("texts");
    text_deserialized.printArray("empty");
    
    std::cout << "\n=== БИНАРНАЯ сериализация ===" << std::endl;
    
    std::ofstream binary_out("array_data.bin", std::ios::binary);
    if (binary_out.is_open()) {
        original.serializeBinary(binary_out);
        binary_out.close();
        std::cout << "Массивы сериализованы в 'array_data.bin'" << std::endl;
    } else {
        std::cerr << "Ошибка открытия файла для записи!" << std::endl;
        return 1;
    }
    
    ArrayM binary_deserialized;
    std::ifstream binary_in("array_data.bin", std::ios::binary);
    if (binary_in.is_open()) {
        binary_deserialized.deserializeBinary(binary_in);
        binary_in.close();
        std::cout << "Массивы десериализованы из 'array_data.bin'" << std::endl;
    } else {
        std::cerr << "Ошибка открытия файла для чтения!" << std::endl;
        return 1;
    }
    
    std::cout << "\nДесериализованные массивы (бинарный формат):\n";
    binary_deserialized.printArray("numbers");
    binary_deserialized.printArray("texts");
    binary_deserialized.printArray("empty");
    
    std::cout << "\n=== Проверка корректности ===" << std::endl;
    
    bool text_match = true;
    bool binary_match = true;
    
    if (original.lengthArray("numbers") != text_deserialized.lengthArray("numbers")) {
        text_match = false;
    } else {
        for (int i = 0; i < original.lengthArray("numbers"); i++) {
            if (original.getArray("numbers", i) != text_deserialized.getArray("numbers", i)) {
                text_match = false;
                break;
            }
        }
    }
    
    if (original.lengthArray("numbers") != binary_deserialized.lengthArray("numbers")) {
        binary_match = false;
    } else {
        for (int i = 0; i < original.lengthArray("numbers"); i++) {
            if (original.getArray("numbers", i) != binary_deserialized.getArray("numbers", i)) {
                binary_match = false;
                break;
            }
        }
    }
    
    if (original.lengthArray("texts") != text_deserialized.lengthArray("texts")) {
        text_match = false;
    } else {
        for (int i = 0; i < original.lengthArray("texts"); i++) {
            if (original.getArray("texts", i) != text_deserialized.getArray("texts", i)) {
                text_match = false;
                break;
            }
        }
    }
    
    if (original.lengthArray("texts") != binary_deserialized.lengthArray("texts")) {
        binary_match = false;
    } else {
        for (int i = 0; i < original.lengthArray("texts"); i++) {
            if (original.getArray("texts", i) != binary_deserialized.getArray("texts", i)) {
                binary_match = false;
                break;
            }
        }
    }
    
    if (original.lengthArray("empty") != text_deserialized.lengthArray("empty")) {
        text_match = false;
    } else {
        for (int i = 0; i < original.lengthArray("empty"); i++) {
            if (original.getArray("empty", i) != text_deserialized.getArray("empty", i)) {
                text_match = false;
                break;
            }
        }
    }
    
    if (original.lengthArray("empty") != binary_deserialized.lengthArray("empty")) {
        binary_match = false;
    } else {
        for (int i = 0; i < original.lengthArray("empty"); i++) {
            if (original.getArray("empty", i) != binary_deserialized.getArray("empty", i)) {
                binary_match = false;
                break;
            }
        }
    }
    
    if (text_match) {
        std::cout << "✓ Текстовая десериализация корректна" << std::endl;
    } else {
        std::cout << "✗ Ошибка в текстовой десериализации" << std::endl;
    }
    
    if (binary_match) {
        std::cout << "✓ Бинарная десериализация корректна" << std::endl;
    } else {
        std::cout << "✗ Ошибка в бинарной десериализации" << std::endl;
    }
    
    return 0;
}