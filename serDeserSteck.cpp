#include "Header.h"
#include <fstream>
#include <iostream>

int main() {
    std::cout << "=== Создание исходных стеков ===" << std::endl;
    
    StackM original_stacks;
    
    original_stacks.createStack("stack1");
    original_stacks.pushStack("stack1", 10);
    original_stacks.pushStack("stack1", 20);
    original_stacks.pushStack("stack1", 30);
    
    original_stacks.createStack("stack2");
    original_stacks.pushStack("stack2", 100);
    original_stacks.pushStack("stack2", 200);
    original_stacks.pushStack("stack2", 300);
    original_stacks.pushStack("stack2", 400);
    
    std::cout << "Исходные стеки:" << std::endl;
    original_stacks.printStack("stack1");
    original_stacks.printStack("stack2");
    
    std::cout << "\n=== ТЕКСТОВАЯ сериализация ===" << std::endl;
    std::ofstream text_out_file("stack_data.txt");
    if (text_out_file.is_open()) {
        original_stacks.serializeText(text_out_file);
        text_out_file.close();
        std::cout << "Стеки сериализованы в 'stack_data.txt'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'stack_data.txt' для записи!" << std::endl;
        return 1;
    }
    
    StackM text_deserialized_stacks;
    std::ifstream text_in_file("stack_data.txt");
    if (text_in_file.is_open()) {
        text_deserialized_stacks.deserializeText(text_in_file);
        text_in_file.close();
        std::cout << "Стеки десериализованы из 'stack_data.txt'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'stack_data.txt' для чтения!" << std::endl;
        return 1;
    }
    
    std::cout << "\n=== Содержимое десериализованных ТЕКСТОВЫХ стеков ===" << std::endl;
    text_deserialized_stacks.printStack("stack1");
    text_deserialized_stacks.printStack("stack2");
    
    std::cout << "\n=== Проверка извлечения элементов ===" << std::endl;
    std::cout << "Извлечение из stack1: " << text_deserialized_stacks.popStack("stack1") << std::endl;
    text_deserialized_stacks.printStack("stack1");
    
    std::cout << "\n=== БИНАРНАЯ сериализация ===" << std::endl;
    std::ofstream binary_out_file("stack_data.bin", std::ios::binary);
    if (binary_out_file.is_open()) {
        original_stacks.serializeBinary(binary_out_file);
        binary_out_file.close();
        std::cout << "Стеки сериализованы в 'stack_data.bin'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'stack_data.bin' для записи!" << std::endl;
        return 1;
    }
    
    StackM binary_deserialized_stacks;
    std::ifstream binary_in_file("stack_data.bin", std::ios::binary);
    if (binary_in_file.is_open()) {
        binary_deserialized_stacks.deserializeBinary(binary_in_file);
        binary_in_file.close();
        std::cout << "Стеки десериализованы из 'stack_data.bin'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'stack_data.bin' для чтения!" << std::endl;
        return 1;
    }
    
    std::cout << "\n=== Содержимое десериализованных БИНАРНЫХ стеков ===" << std::endl;
    binary_deserialized_stacks.printStack("stack1");
    binary_deserialized_stacks.printStack("stack2");
    
    std::cout << "\n=== Сравнение с исходными стеками ===" << std::endl;
    
    original_stacks.printStack("stack1");
    binary_deserialized_stacks.printStack("stack1");
    
    std::cout << "Сравнение завершено." << std::endl;
    
    return 0;
}