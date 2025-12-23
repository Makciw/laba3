#include "Header.h"
#include <fstream>
#include <iostream>

int main() {
    std::cout << "=== Создание исходных деревьев ===" << std::endl;
    
    BinaryTreeM original_trees;
    
    original_trees.createTree("tree1");
    original_trees.insertAVL("tree1", 50);
    original_trees.insertAVL("tree1", 30);
    original_trees.insertAVL("tree1", 70);
    original_trees.insertAVL("tree1", 20);
    original_trees.insertAVL("tree1", 40);
    
    original_trees.createTree("tree2");
    original_trees.insertAVL("tree2", 100);
    original_trees.insertAVL("tree2", 50);
    original_trees.insertAVL("tree2", 150);
    original_trees.insertAVL("tree2", 25);
    original_trees.insertAVL("tree2", 75);
    original_trees.insertAVL("tree2", 125);
    
    std::cout << "Исходные деревья:" << std::endl;
    original_trees.printAVL("tree1");
    original_trees.printAVL("tree2");
    
    std::cout << "\n=== Проверка поиска ===" << std::endl;
    std::cout << "Поиск 40 в tree1: " << (original_trees.searchAVL("tree1", 40) ? "найден" : "не найден") << std::endl;
    std::cout << "Поиск 60 в tree1: " << (original_trees.searchAVL("tree1", 60) ? "найден" : "не найден") << std::endl;
    
    std::cout << "\n=== ТЕКСТОВАЯ сериализация ===" << std::endl;
    std::ofstream text_out_file("tree_data.txt");
    if (text_out_file.is_open()) {
        original_trees.serializeText(text_out_file);
        text_out_file.close();
        std::cout << "Деревья сериализованы в 'tree_data.txt'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'tree_data.txt' для записи!" << std::endl;
        return 1;
    }
    
    BinaryTreeM text_deserialized_trees;
    std::ifstream text_in_file("tree_data.txt");
    if (text_in_file.is_open()) {
        text_deserialized_trees.deserializeText(text_in_file);
        text_in_file.close();
        std::cout << "Деревья десериализованы из 'tree_data.txt'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'tree_data.txt' для чтения!" << std::endl;
        return 1;
    }
    
    std::cout << "\n=== Содержимое десериализованных ТЕКСТОВЫХ деревьев ===" << std::endl;
    text_deserialized_trees.printAVL("tree1");
    text_deserialized_trees.printAVL("tree2");
    
    std::cout << "\n=== БИНАРНАЯ сериализация ===" << std::endl;
    std::ofstream binary_out_file("tree_data.bin", std::ios::binary);
    if (binary_out_file.is_open()) {
        original_trees.serializeBinary(binary_out_file);
        binary_out_file.close();
        std::cout << "Деревья сериализованы в 'tree_data.bin'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'tree_data.bin' для записи!" << std::endl;
        return 1;
    }
    
    BinaryTreeM binary_deserialized_trees;
    std::ifstream binary_in_file("tree_data.bin", std::ios::binary);
    if (binary_in_file.is_open()) {
        binary_deserialized_trees.deserializeBinary(binary_in_file);
        binary_in_file.close();
        std::cout << "Деревья десериализованы из 'tree_data.bin'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'tree_data.bin' для чтения!" << std::endl;
        return 1;
    }
    
    std::cout << "\n=== Содержимое десериализованных БИНАРНЫХ деревьев ===" << std::endl;
    binary_deserialized_trees.printAVL("tree1");
    binary_deserialized_trees.printAVL("tree2");
    
    std::cout << "\n=== Сравнение с исходными деревьями ===" << std::endl;
    
    std::cout << "Исходное дерево tree1: ";
    original_trees.printAVL("tree1");
    std::cout << "Десериализованное дерево tree1: ";
    binary_deserialized_trees.printAVL("tree1");
    
    std::cout << "Проверка поиска в десериализованном дереве:" << std::endl;
    std::cout << "Поиск 40: " << (binary_deserialized_trees.searchAVL("tree1", 40) ? "найден" : "не найден") << std::endl;
    std::cout << "Поиск 60: " << (binary_deserialized_trees.searchAVL("tree1", 60) ? "найден" : "не найден") << std::endl;
    
    return 0;
}