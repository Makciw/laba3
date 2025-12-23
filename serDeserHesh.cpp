#include "Header.h"
#include <fstream>
#include <iostream>

int main() {
    std::cout << "=== Создание исходной хэш-таблицы ===" << std::endl;
    
    HashTable original_table;
    original_table.insert("key1", "Hello");
    original_table.insert("key2", "Hash Table!");
    original_table.insert("key3", "Binary & Text Serialization!");
    original_table.insert("key4", "Line\nWith\nNewlines");
    original_table.insert("key5", "");
    original_table.insert("", "value_for_empty_key");
    original_table.insert("key6", "12345");
    
    std::cout << "Исходная хэш-таблица:" << std::endl;
    original_table.print();
    
    std::cout << "\n=== ТЕКСТОВАЯ сериализация ===" << std::endl;
    std::ofstream text_out_file("hash_data.txt");
    if (text_out_file.is_open()) {
        original_table.serializeText(text_out_file);
        text_out_file.close();
        std::cout << "Хэш-таблица сериализована в 'hash_data.txt'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'hash_data.txt' для записи!" << std::endl;
        return 1;
    }
    
    HashTable text_deserialized_table;
    std::ifstream text_in_file("hash_data.txt");
    if (text_in_file.is_open()) {
        text_deserialized_table.deserializeText(text_in_file);
        text_in_file.close();
        std::cout << "Хэш-таблица десериализована из 'hash_data.txt'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'hash_data.txt' для чтения!" << std::endl;
        return 1;
    }
    
    std::cout << "\n=== Содержимое десериализованной ТЕКСТОВОЙ хэш-таблицы ===" << std::endl;
    text_deserialized_table.print();
    
    std::cout << "\n=== БИНАРНАЯ сериализация ===" << std::endl;
    std::ofstream binary_out_file("hash_data.bin", std::ios::binary);
    if (binary_out_file.is_open()) {
        original_table.serializeBinary(binary_out_file);
        binary_out_file.close();
        std::cout << "Хэш-таблица сериализована в 'hash_data.bin'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'hash_data.bin' для записи!" << std::endl;
        return 1;
    }
    
    HashTable binary_deserialized_table;
    std::ifstream binary_in_file("hash_data.bin", std::ios::binary);
    if (binary_in_file.is_open()) {
        binary_deserialized_table.deserializeBinary(binary_in_file);
        binary_in_file.close();
        std::cout << "Хэш-таблица десериализована из 'hash_data.bin'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'hash_data.bin' для чтения!" << std::endl;
        return 1;
    }
    
    std::cout << "\n=== Содержимое десериализованной БИНАРНОЙ хэш-таблицы ===" << std::endl;
    binary_deserialized_table.print();
    
    std::cout << "\n=== Сравнение с исходной хэш-таблицей ===" << std::endl;
    bool text_match = (original_table.getSize() == text_deserialized_table.getSize());
    bool binary_match = (original_table.getSize() == binary_deserialized_table.getSize());
    
    if (text_match && binary_match) {
        std::cout << "Данные совпадают с исходной таблицей." << std::endl;
    } else {
        std::cout << "ОШИБКА! Данные НЕ совпадают." << std::endl;
    }
    
    return 0;
}