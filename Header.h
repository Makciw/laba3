#pragma once
#include <iostream>
#include <cstdlib>
#include <sstream>
#include <string>
#include <vector>
#include <locale.h>
#include <functional>
#include <fstream>
#include <list>
#include <cmath>
#include <algorithm>

using namespace std;

const int MAX_ARRAYS = 100;

struct Array {
    string name;
    string* data;
    int size;
    int capacity;
};

class ArrayM {
private:
    Array arrays[MAX_ARRAYS];
    int arrayCount;

public:
    ArrayM();
    ~ArrayM();
    void createArray(const string& name, int initialCapacity);
    void pushBack(const string& name, const string& value);
    void insertArray(const string& name, int index, const string& value);
    string getArray(const string& name, int index);
    void setArray(const string& name, int index, const string& value);
    void removeArray(const string& name, int index);
    int lengthArray(const string& name);
    void printArray(const string& name);
    void serializeText(std::ostream& out) const;
    void deserializeText(std::istream& in);
    
    void serializeBinary(std::ostream& out) const;
    void deserializeBinary(std::istream& in);

    void freeAllArrays();

    void loadArraysFromFile(const string& filename);
    void saveArraysToFile(const string& filename);

    int findArray(const string& name);
};


struct Node {
    string value;
    Node* next;
};

struct List {
    string name;
    Node* head;
};

class LinkedListM {
public:
    static const int MAX_LISTS = 100;

private:
    List lists[MAX_LISTS];
    int listCount;

public:
    LinkedListM();
    ~LinkedListM();
    void createList(const string& name);
    void pushHead(const string& name, const string& value);
    void pushTail(const string& name, const string& value);
    void insertAfter(const string& name, const string& afterValue, const string& newValue);
    void insertBefore(const string& name, const string& beforeValue, const string& newValue);
    void removeValue(const string& name, const string& value);
    void deleteHead(const string& name);
    void deleteTail(const string& name);
    void deleteBefore(const string& name, const string& value);
    void deleteAfter(const string& name, const string& value);

    int findValue(const string& name, const string& value);
    void printList(const string& name);
    void printListRev(const string& name);

    void loadLists(const string& filename);
    void saveLists(const string& filename);

    void serializeText(std::ostream& out) const;
    void deserializeText(std::istream& in);
    
    void serializeBinary(std::ostream& out) const;
    void deserializeBinary(std::istream& in);

    void freeL();

    int findL(const string& name);

private:
    void printRev(Node* node);
};

struct DNode {
    string value;
    DNode* next;
    DNode* prev;
};

struct DList {
    string name;
    DNode* head;
    DNode* tail;
};

class DoublyLinkedListM {
public:
    static const int MAX_LISTS = 100;

private:
    DList lists3[MAX_LISTS];
    int listCount3;

public:
    DoublyLinkedListM();
    ~DoublyLinkedListM();
    void createList3(const string& name);
    void pushHead3(const string& name, const string& value);
    void pushTail3(const string& name, const string& value);
    void insertAfter3(const string& name, const string& afterValue, const string& newValue);
    void insertBefore3(const string& name, const string& beforeValue, const string& newValue);
    void removeHead3(const string& name);
    void removeTail3(const string& name);
    void removeBefore3(const string& name, const string& value);
    void removeValue3(const string& name, const string& value);
    void removeAfter3(const string& name, const string& value);

    int findValue3(const string& name, const string& value);
    void printList3(const string& name);
    void printListReverse3(const string& name);

    void loadLists3(const string& filename);
    void saveLists3(const string& filename);

    void serializeText(std::ostream& out) const;
    void deserializeText(std::istream& in);
    
    void serializeBinary(std::ostream& out) const;
    void deserializeBinary(std::istream& in);

    void freeL3();

    int findL3(const string& name);
};


const int MAX_STACKS = 100;
const int MAX_SIZE = 100;

struct Stack {
    string name;
    int data[MAX_SIZE];
    int top;
};

class StackM {
private:
    Stack stacks[MAX_STACKS];
    int stackCount;

public:
    StackM();

    void createStack(const string& name);
    void pushStack(const string& name, int value);
    string popStack(const string& name);
    void printStack(const string& name);
    void freeAllStacks();

    void saveS(const string& filename);
    void loadS(const string& filename);

    void serializeText(std::ostream& out) const;
    void deserializeText(std::istream& in);
    void serializeBinary(std::ostream& out) const;
    void deserializeBinary(std::istream& in);

    int findStack(const string& name);
};

const int MAX_QUEUES = 100;

struct Queue {
    string name;
    int data[MAX_SIZE];
    int front;
    int rear;
    int size;
};

class QueueM {
private:
    Queue queues[MAX_QUEUES];
    int queueCount;

public:
    QueueM();

    void createQueue(const string& name);
    void pushQueue(const string& name, int value);
    string popQueue(const string& name);
    void printQueue(const string& name);
    void freeAllQueues();

    void saveQ(const string& filename);
    void loadQ(const string& filename);

    void serializeText(std::ostream& out) const;
    void deserializeText(std::istream& in);
    void serializeBinary(std::ostream& out) const;
    void deserializeBinary(std::istream& in);

    int findQueue(const string& name);
};

struct AVLNode {
    int value;
    AVLNode* left;
    AVLNode* right;
    int height;
};

struct AVLTree {
    string name;
    AVLNode* root;
};

class BinaryTreeM {
private:
    static const int MAX_TREES = 100;
    AVLTree trees[MAX_TREES];
    int treeCount;

public:
    BinaryTreeM();
    ~BinaryTreeM();
    void createTree(const string& name);
    void insertAVL(const string& name, int value);
    void deleteAVL(const string& name, int value);
    bool searchAVL(const string& name, int value);
    void printAVL(const string& name);
    void freeAllAVLTrees();

    void saveTrees(const string& filename);
    void loadTrees(const string& filename);

    void serializeText(std::ostream& out) const;
    void deserializeText(std::istream& in);
    void serializeBinary(std::ostream& out) const;
    void deserializeBinary(std::istream& in);

    int findTree(const string& name);

private:
    int height(AVLNode* node);
    int balanceFactor(AVLNode* node);
    AVLNode* rRight(AVLNode* y);
    AVLNode* rLeft(AVLNode* x);
    AVLNode* createNode(int value);
    AVLNode* insertNode(AVLNode* node, int value);
    AVLNode* minValueNode(AVLNode* node);
    AVLNode* deleteNode(AVLNode* root, int value);
    bool searchNode(AVLNode* node, int value);
    void inOrder(AVLNode* node);
    void freeTree(AVLNode* node);
};

struct HashNode {
    string key;
    string value;

    HashNode(const string& k, const string& v) : key(k), value(v) {}
};

class HashTable {
private:
    static const int DEFAULT_CAPACITY = 100;
    vector<list<HashNode>> table;
    int capacity;
    int size;

    void rehash();

public:
    HashTable(int initialCapacity = DEFAULT_CAPACITY);
    ~HashTable();

    void insert(const string& key, const string& value);
    bool remove(const string& key);
    bool search(const string& key, string& value) const;

    void print() const;
    int getSize() const;
    int getCapacity() const;
    bool isEmpty() const;
    int hashFunction(const string& key) const;

    void serializeText(std::ostream& out) const;
    void deserializeText(std::istream& in);
    void serializeBinary(std::ostream& out) const;
    void deserializeBinary(std::istream& in);

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;
};