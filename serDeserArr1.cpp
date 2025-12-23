#include "Header.h"
#include <fstream>
#include <iostream>

int main() {
    std::cout << "=== Создание исходного менеджера списков ===" << std::endl;
    
    LinkedListM original;
    
    original.createList("list1");
    original.pushTail("list1", "first");
    original.pushTail("list1", "second");
    original.pushTail("list1", "third");
    
    original.createList("list2");
    original.pushTail("list2", "hello");
    original.pushTail("list2", "world");
    original.pushTail("list2", "new\nline");
    
    original.createList("empty");
    
    std::cout << "\nИсходные списки:\n";
    original.printList("list1");
    original.printList("list2");
    original.printList("empty");
    
    std::cout << "\n=== ТЕКСТОВАЯ сериализация ===" << std::endl;
    
    std::ofstream text_out("linkedlist_data.txt");
    if (text_out.is_open()) {
        original.serializeText(text_out);
        text_out.close();
        std::cout << "Списки сериализованы в 'linkedlist_data.txt'" << std::endl;
    } else {
        std::cerr << "Ошибка открытия файла для записи!" << std::endl;
        return 1;
    }
    
    LinkedListM text_deserialized;
    std::ifstream text_in("linkedlist_data.txt");
    if (text_in.is_open()) {
        text_deserialized.deserializeText(text_in);
        text_in.close();
        std::cout << "Списки десериализованы из 'linkedlist_data.txt'" << std::endl;
    } else {
        std::cerr << "Ошибка открытия файла для чтения!" << std::endl;
        return 1;
    }
    
    std::cout << "\nДесериализованные списки (текстовый формат):\n";
    text_deserialized.printList("list1");
    text_deserialized.printList("list2");
    text_deserialized.printList("empty");
    
    std::cout << "\n=== БИНАРНАЯ сериализация ===" << std::endl;
    
    std::ofstream binary_out("linkedlist_data.bin", std::ios::binary);
    if (binary_out.is_open()) {
        original.serializeBinary(binary_out);
        binary_out.close();
        std::cout << "Списки сериализованы в 'linkedlist_data.bin'" << std::endl;
    } else {
        std::cerr << "Ошибка открытия файла для записи!" << std::endl;
        return 1;
    }
    
    LinkedListM binary_deserialized;
    std::ifstream binary_in("linkedlist_data.bin", std::ios::binary);
    if (binary_in.is_open()) {
        binary_deserialized.deserializeBinary(binary_in);
        binary_in.close();
        std::cout << "Списки десериализованы из 'linkedlist_data.bin'" << std::endl;
    } else {
        std::cerr << "Ошибка открытия файла для чтения!" << std::endl;
        return 1;
    }
    
    std::cout << "\nДесериализованные списки (бинарный формат):\n";
    binary_deserialized.printList("list1");
    binary_deserialized.printList("list2");
    binary_deserialized.printList("empty");
    
    std::cout << "\n=== Проверка корректности ===" << std::endl;
    
    bool text_match = true;
    bool binary_match = true;
    
    if (text_deserialized.findValue("list1", "first") != 0) text_match = false;
    if (text_deserialized.findValue("list1", "second") != 1) text_match = false;
    if (text_deserialized.findValue("list1", "third") != 2) text_match = false;
    
    if (binary_deserialized.findValue("list1", "first") != 0) binary_match = false;
    if (binary_deserialized.findValue("list1", "second") != 1) binary_match = false;
    if (binary_deserialized.findValue("list1", "third") != 2) binary_match = false;
    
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