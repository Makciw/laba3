#include "Header.h"
#include <fstream>
#include <iostream>

int main() {
    std::cout << "=== Создание исходных очередей ===" << std::endl;
    
    QueueM original_queues;
    
    original_queues.createQueue("queue1");
    original_queues.pushQueue("queue1", 10);
    original_queues.pushQueue("queue1", 20);
    original_queues.pushQueue("queue1", 30);
    
    original_queues.createQueue("queue2");
    original_queues.pushQueue("queue2", 100);
    original_queues.pushQueue("queue2", 200);
    original_queues.pushQueue("queue2", 300);
    original_queues.pushQueue("queue2", 400);
    
    std::cout << "Исходные очереди:" << std::endl;
    original_queues.printQueue("queue1");
    original_queues.printQueue("queue2");
    
    std::cout << "\n=== ТЕКСТОВАЯ сериализация ===" << std::endl;
    std::ofstream text_out_file("queue_data.txt");
    if (text_out_file.is_open()) {
        original_queues.serializeText(text_out_file);
        text_out_file.close();
        std::cout << "Очереди сериализованы в 'queue_data.txt'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'queue_data.txt' для записи!" << std::endl;
        return 1;
    }
    
    QueueM text_deserialized_queues;
    std::ifstream text_in_file("queue_data.txt");
    if (text_in_file.is_open()) {
        text_deserialized_queues.deserializeText(text_in_file);
        text_in_file.close();
        std::cout << "Очереди десериализованы из 'queue_data.txt'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'queue_data.txt' для чтения!" << std::endl;
        return 1;
    }
    
    std::cout << "\n=== Содержимое десериализованных ТЕКСТОВЫХ очередей ===" << std::endl;
    text_deserialized_queues.printQueue("queue1");
    text_deserialized_queues.printQueue("queue2");
    
    std::cout << "\n=== Проверка извлечения элементов ===" << std::endl;
    std::cout << "Извлечение из queue1: " << text_deserialized_queues.popQueue("queue1") << std::endl;
    text_deserialized_queues.printQueue("queue1");
    
    std::cout << "\n=== БИНАРНАЯ сериализация ===" << std::endl;
    std::ofstream binary_out_file("queue_data.bin", std::ios::binary);
    if (binary_out_file.is_open()) {
        original_queues.serializeBinary(binary_out_file);
        binary_out_file.close();
        std::cout << "Очереди сериализованы в 'queue_data.bin'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'queue_data.bin' для записи!" << std::endl;
        return 1;
    }
    
    QueueM binary_deserialized_queues;
    std::ifstream binary_in_file("queue_data.bin", std::ios::binary);
    if (binary_in_file.is_open()) {
        binary_deserialized_queues.deserializeBinary(binary_in_file);
        binary_in_file.close();
        std::cout << "Очереди десериализованы из 'queue_data.bin'" << std::endl;
    } else {
        std::cerr << "Ошибка: не удалось открыть 'queue_data.bin' для чтения!" << std::endl;
        return 1;
    }
    
    std::cout << "\n=== Содержимое десериализованных БИНАРНЫХ очередей ===" << std::endl;
    binary_deserialized_queues.printQueue("queue1");
    binary_deserialized_queues.printQueue("queue2");
    
    std::cout << "\n=== Сравнение с исходными очередями ===" << std::endl;
    
    original_queues.printQueue("queue1");
    binary_deserialized_queues.printQueue("queue1");
    
    std::cout << "Сравнение завершено." << std::endl;
    
    return 0;
}