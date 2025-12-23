#include "Header.h"

BinaryTreeM::BinaryTreeM() : treeCount(0) {
    for (int i = 0; i < MAX_TREES; i++) {
        trees[i].root = nullptr;
    }
}

BinaryTreeM::~BinaryTreeM() {
    freeAllAVLTrees();
}

int BinaryTreeM::findTree(const string& name) {
    for (int i = 0; i < treeCount; i++)
        if (trees[i].name == name) return i;
    return -1;
}

void BinaryTreeM::createTree(const string& name) {
    if (findTree(name) != -1) { cout << "Дерево уже существует.\n"; return; }
    if (treeCount >= MAX_TREES) { cout << "Достигнут максимум деревьев.\n"; return; }
    trees[treeCount].name = name;
    trees[treeCount].root = nullptr;
    treeCount++;
}

int BinaryTreeM::height(AVLNode* node) {
    return node ? node->height : 0;
}

int BinaryTreeM::balanceFactor(AVLNode* node) {
    return node ? height(node->left) - height(node->right) : 0;
}

AVLNode* BinaryTreeM::rRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    return x;
}

AVLNode* BinaryTreeM::rLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    return y;
}

AVLNode* BinaryTreeM::createNode(int value) {
    AVLNode* node = new AVLNode;
    node->value = value;
    node->left = node->right = nullptr;
    node->height = 1;
    return node;
}

AVLNode* BinaryTreeM::insertNode(AVLNode* node, int value) {
    if (!node) return createNode(value);
    if (value < node->value) {
        node->left = insertNode(node->left, value);
    }
    else if (value > node->value) {
        node->right = insertNode(node->right, value);
    }
    else return node;

    node->height = 1 + max(height(node->left), height(node->right));
    int bf = balanceFactor(node);

    if (bf > 1 && value < node->left->value) return rRight(node);
    if (bf < -1 && value > node->right->value) return rLeft(node);
    if (bf > 1 && value > node->left->value) {
        node->left = rLeft(node->left);
        return rRight(node);
    }
    if (bf < -1 && value < node->right->value) {
        node->right = rRight(node->right);
        return rLeft(node);
    }
    return node;
}

AVLNode* BinaryTreeM::minValueNode(AVLNode* node) {
    AVLNode* current = node;
    while (current->left) current = current->left;
    return current;
}

AVLNode* BinaryTreeM::deleteNode(AVLNode* root, int value) {
    if (!root) return root;
    if (value < root->value) root->left = deleteNode(root->left, value);
    else if (value > root->value) root->right = deleteNode(root->right, value);
    else {
        if (!root->left || !root->right) {
            AVLNode* temp = root->left ? root->left : root->right;
            if (!temp) { temp = root; root = nullptr; }
            else *root = *temp;
            delete temp;
        }
        else {
            AVLNode* temp = minValueNode(root->right);
            root->value = temp->value;
            root->right = deleteNode(root->right, temp->value);
        }
    }
    if (!root) return root;

    root->height = 1 + max(height(root->left), height(root->right));
    int bf = balanceFactor(root);

    if (bf > 1 && balanceFactor(root->left) >= 0) return rRight(root);
    if (bf > 1 && balanceFactor(root->left) < 0) {
        root->left = rLeft(root->left);
        return rRight(root);
    }
    if (bf < -1 && balanceFactor(root->right) <= 0) return rLeft(root);
    if (bf < -1 && balanceFactor(root->right) > 0) {
        root->right = rRight(root->right);
        return rLeft(root);
    }
    return root;
}

bool BinaryTreeM::searchNode(AVLNode* node, int value) {
    if (!node) return false;
    if (value == node->value) return true;
    if (value < node->value) return searchNode(node->left, value);
    return searchNode(node->right, value);
}

void BinaryTreeM::inOrder(AVLNode* node) {
    if (!node) return;
    inOrder(node->left);
    cout << node->value << " ";
    inOrder(node->right);
}

void BinaryTreeM::freeTree(AVLNode* node) {
    if (!node) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}

void BinaryTreeM::insertAVL(const string& name, int value) {
    int idx = findTree(name);
    if (idx == -1) { cout << "Дерево не найдено.\n"; return; }
    trees[idx].root = insertNode(trees[idx].root, value);
}

void BinaryTreeM::deleteAVL(const string& name, int value) {
    int idx = findTree(name);
    if (idx == -1) { cout << "Дерево не найдено.\n"; return; }
    trees[idx].root = deleteNode(trees[idx].root, value);
}

bool BinaryTreeM::searchAVL(const string& name, int value) {
    int idx = findTree(name);
    if (idx == -1) { cout << "Дерево не найдено.\n"; return false; }
    return searchNode(trees[idx].root, value);
}

void BinaryTreeM::printAVL(const string& name) {
    int idx = findTree(name);
    if (idx == -1) { cout << "Дерево не найдено.\n"; return; }
    cout << "Дерево \"" << name << "\": ";
    inOrder(trees[idx].root);
    cout << "\n";
}

void BinaryTreeM::freeAllAVLTrees() {
    for (int i = 0; i < treeCount; i++) {
        freeTree(trees[i].root);
        trees[i].root = nullptr;
    }
    treeCount = 0;
}

void BinaryTreeM::saveTrees(const string& filename) {
    ofstream out(filename);
    if (!out.is_open()) {
        cout << "Файл не открылся.\n";
        return;
    }

    out << treeCount << "\n";
    for (int i = 0; i < treeCount; i++) {
        out << trees[i].name << " ";
        vector<int> values;

        function<void(AVLNode*)> collect = [&](AVLNode* node) {
            if (!node) return;
            collect(node->left);
            values.push_back(node->value);
            collect(node->right);
            };
        collect(trees[i].root);

        out << values.size() << " ";
        for (int v : values) out << v << " ";
        out << "\n";
    }

    out.close();
}

void BinaryTreeM::loadTrees(const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cout << "Файл не открылся.\n";
        return;
    }

    freeAllAVLTrees();

    int count;
    in >> count;
    for (int i = 0; i < count; i++) {
        string name;
        int size;
        in >> name >> size;
        createTree(name);
        int idx = findTree(name);
        for (int j = 0; j < size; j++) {
            int val;
            in >> val;
            trees[idx].root = insertNode(trees[idx].root, val);
        }
    }
}

void BinaryTreeM::serializeText(std::ostream& out) const {
    out << treeCount << "\n";
    
    for (int i = 0; i < treeCount; i++) {
        out << trees[i].name << "\n";
        
        vector<int> values;
        function<void(AVLNode*)> collect = [&](AVLNode* node) {
            if (!node) return;
            collect(node->left);
            values.push_back(node->value);
            collect(node->right);
        };
        collect(trees[i].root);
        
        out << values.size() << "\n";
        for (size_t j = 0; j < values.size(); j++) {
            out << values[j];
            if (j < values.size() - 1) out << " ";
        }
        out << "\n";
    }
}

void BinaryTreeM::deserializeText(std::istream& in) {
    freeAllAVLTrees();
    
    in >> treeCount;
    in.ignore();
    
    for (int i = 0; i < treeCount; i++) {
        getline(in, trees[i].name);
        
        int size;
        in >> size;
        in.ignore();
        
        vector<int> values(size);
        for (int j = 0; j < size; j++) {
            in >> values[j];
        }
        in.ignore();
        
        for (int value : values) {
            insertAVL(trees[i].name, value);
        }
    }
}

void BinaryTreeM::serializeBinary(std::ostream& out) const {
    out.write(reinterpret_cast<const char*>(&treeCount), sizeof(treeCount));
    
    for (int i = 0; i < treeCount; i++) {
        size_t nameLen = trees[i].name.length();
        out.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
        out.write(trees[i].name.c_str(), nameLen);
        
        vector<int> values;
        function<void(AVLNode*)> collect = [&](AVLNode* node) {
            if (!node) return;
            collect(node->left);
            values.push_back(node->value);
            collect(node->right);
        };
        collect(trees[i].root);
        
        int size = static_cast<int>(values.size());
        out.write(reinterpret_cast<const char*>(&size), sizeof(size));
        
        for (int value : values) {
            out.write(reinterpret_cast<const char*>(&value), sizeof(int));
        }
    }
}

void BinaryTreeM::deserializeBinary(std::istream& in) {
    freeAllAVLTrees();
    
    in.read(reinterpret_cast<char*>(&treeCount), sizeof(treeCount));
    
    for (int i = 0; i < treeCount; i++) {
        size_t nameLen;
        in.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
        char* nameBuffer = new char[nameLen + 1];
        in.read(nameBuffer, nameLen);
        nameBuffer[nameLen] = '\0';
        trees[i].name = nameBuffer;
        delete[] nameBuffer;
        
        int size;
        in.read(reinterpret_cast<char*>(&size), sizeof(size));
        
        vector<int> values(size);
        for (int j = 0; j < size; j++) {
            int value;
            in.read(reinterpret_cast<char*>(&value), sizeof(int));
            values[j] = value;
        }
        
        for (int value : values) {
            insertAVL(trees[i].name, value);
        }
    }
}