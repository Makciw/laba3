#include "Header.h"
#include <fstream>
#include <iostream>

int main() {
    std::cout << "=== Создание исходных двусвязных списков ===" << std::endl;
    
    DoublyLinkedListM original_lists;
    
    original_lists.createList3("list1");
    original_lists.pushTail3("list1", "Hello");
    original_lists.pushTail3("list1", "World");
    original_lists.pushTail3("list1", "Test\nWith\nNewlines");
    
    original_lists.createList3("list2");
    original_lists.pushTail3("list2", "Value1");
    original_lists.pushTail3("list2", "Value2");
    original_lists.pushTail3("list2", "Value3");
    
    std::cout << "Исходные списки:" << std::endl;
    original_lists.printList3("list1");
    original_lists.printList3("list2");
    
    std::cout << "\n=== ТЕКСТОВАЯ сериализация ===" << std::endl;
    std::ofstream text_out_file("dll_data.txt");
    if (text_out_file.is_open()) {
        original_lists.serializeText(text_out_file);
        text_out_file.close();
        std::cout << "Двусвязные списки сериализованы в 'dll_data.txt'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'dll_data.txt' для записи!" << std::endl;
        return 1;
    }
    
    DoublyLinkedListM text_deserialized_lists;
    std::ifstream text_in_file("dll_data.txt");
    if (text_in_file.is_open()) {
        text_deserialized_lists.deserializeText(text_in_file);
        text_in_file.close();
        std::cout << "Двусвязные списки десериализованы из 'dll_data.txt'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'dll_data.txt' для чтения!" << std::endl;
        return 1;
    }
    
    std::cout << "\n=== Содержимое десериализованных ТЕКСТОВЫХ списков ===" << std::endl;
    text_deserialized_lists.printList3("list1");
    text_deserialized_lists.printList3("list2");
    
    std::cout << "\n=== БИНАРНАЯ сериализация ===" << std::endl;
    std::ofstream binary_out_file("dll_data.bin", std::ios::binary);
    if (binary_out_file.is_open()) {
        original_lists.serializeBinary(binary_out_file);
        binary_out_file.close();
        std::cout << "Двусвязные списки сериализованы в 'dll_data.bin'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'dll_data.bin' для записи!" << std::endl;
        return 1;
    }
    
    DoublyLinkedListM binary_deserialized_lists;
    std::ifstream binary_in_file("dll_data.bin", std::ios::binary);
    if (binary_in_file.is_open()) {
        binary_deserialized_lists.deserializeBinary(binary_in_file);
        binary_in_file.close();
        std::cout << "Двусвязные списки десериализованы из 'dll_data.bin'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'dll_data.bin' для чтения!" << std::endl;
        return 1;
    }
    
    std::cout << "\n=== Содержимое десериализованных БИНАРНЫХ списков ===" << std::endl;
    binary_deserialized_lists.printList3("list1");
    binary_deserialized_lists.printList3("list2");
    
    std::cout << "\n=== Проверка обратного порядка ===" << std::endl;
    std::cout << "Оригинальный list1 в обратном порядке:" << std::endl;
    original_lists.printListReverse3("list1");
    std::cout << "Десериализованный list1 в обратном порядке:" << std::endl;
    binary_deserialized_lists.printListReverse3("list1");
    
    return 0;
}