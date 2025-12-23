# Компилятор и флаги
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -I.
LDFLAGS = 

# Исходные файлы
HEADER = Header.h

CPP_SOURCES = \
	arr.cpp \
	arr1.cpp \
	arr2.cpp \
	stek.cpp \
	Queue.cpp \
	Tree.cpp \
	hesh.cpp

SERDESER_SOURCES = \
	serDeserArr.cpp \
	serDeserArr1.cpp \
	serDeserArr2.cpp \
	serDeserSteck.cpp \
	serDeserQuery.cpp \
	serDeserTree.cpp \
	serDeserHesh.cpp

# Исполняемые файлы
SERDESER_EXECUTABLES = \
	serDeserArr \
	serDeserArr1 \
	serDeserArr2 \
	serDeserSteck \
	serDeserQuery \
	serDeserTree \
	serDeserHesh

# Правила сборки по умолчанию
all: $(SERDESER_EXECUTABLES)

# Правило для каждого теста сериализации/десериализации
serDeserArr: serDeserArr.o arr.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

serDeserArr1: serDeserArr1.o arr1.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

serDeserArr2: serDeserArr2.o arr2.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

serDeserSteck: serDeserSteck.o stek.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

serDeserQuery: serDeserQuery.o Queue.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

serDeserTree: serDeserTree.o Tree.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

serDeserHesh: serDeserHesh.o hesh.o
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# Правила компиляции .cpp файлов в .o файлы
%.o: %.cpp $(HEADER)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Запуск всех тестов
run-all: all
	@echo "=== Запуск всех тестов сериализации/десериализации ==="
	@echo ""
	@echo "Тестирование массивов (ArrayM):"
	@./serDeserArr
	@echo ""
	@echo "Тестирование односвязных списков (LinkedListM):"
	@./serDeserArr1
	@echo ""
	@echo "Тестирование двусвязных списков (DoublyLinkedListM):"
	@./serDeserArr2
	@echo ""
	@echo "Тестирование стеков (StackM):"
	@./serDeserSteck
	@echo ""
	@echo "Тестирование очередей (QueueM):"
	@./serDeserQuery
	@echo ""
	@echo "Тестирование AVL деревьев (BinaryTreeM):"
	@./serDeserTree
	@echo ""
	@echo "Тестирование хэш-таблиц (HashTable):"
	@./serDeserHesh
	@echo ""
	@echo "=== Все тесты завершены ==="

# Очистка
clean:
	rm -f *.o $(SERDESER_EXECUTABLES) *.txt *.bin

# Запуск конкретного теста
run-array: serDeserArr
	./serDeserArr

run-linkedlist: serDeserArr1
	./serDeserArr1

run-doublylinkedlist: serDeserArr2
	./serDeserArr2

run-stack: serDeserSteck
	./serDeserSteck

run-queue: serDeserQuery
	./serDeserQuery

run-tree: serDeserTree
	./serDeserTree

run-hash: serDeserHesh
	./serDeserHesh

# Псевдонимы
test: run-all
arrays: run-array
lists: run-linkedlist
dll: run-doublylinkedlist
stacks: run-stack
queues: run-queue
trees: run-tree
hash: run-hash