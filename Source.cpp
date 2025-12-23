#include "Header.h"

vector<string> splitQuery(const string& query) {
    istringstream iss(query);
    vector<string> tokens;
    string token;
    while (iss >> token) tokens.push_back(token);
    return tokens;
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "Russian");
    string filename;
    string query;

    if (argc < 5) {
        cerr << "Использование: ./dbms --file file.data --query 'COMMAND'\n";
        return 1;
    }

    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];
        if (arg == "--file" && i + 1 < argc) filename = argv[++i];
        else if (arg == "--query" && i + 1 < argc) query = argv[++i];
    }

    if (filename.empty() || query.empty()) {
        cerr << "Ошибка: требуется указать --file и --query\n";
        return 1;
    }

    auto tokens = splitQuery(query);
    if (tokens.empty()) { cerr << "Ошибка: пустой запрос.\n"; return 1; }

    string command = tokens[0];

    if (command[0] == 'M'){
        ArrayM array;
        array.loadArraysFromFile(filename);
        if (command == "MCREATE" && tokens.size() == 3) {
            array.createArray(tokens[1], stoi(tokens[2]));
        }
        else if (command == "MPUSH" && tokens.size() == 3) {
            array.pushBack(tokens[1], tokens[2]);
        }
        else if (command == "MINSERT" && tokens.size() == 4) {
            array.insertArray(tokens[1], stoi(tokens[2]), tokens[3]);
        }
        else if (command == "MSEARCH" && tokens.size() == 3) {
            cout << array.getArray(tokens[1], stoi(tokens[2])) << endl;
        }
        else if (command == "MREMOVE" && tokens.size() == 3) {
            array.removeArray(tokens[1], stoi(tokens[2]));
        }
        else if (command == "MSET" && tokens.size() == 4) {
            array.setArray(tokens[1], stoi(tokens[2]), tokens[3]);
        }
        else if (command == "MLEN" && tokens.size() == 2) {
            cout << array.lengthArray(tokens[1]) << endl;
        }
        else if (command == "MGET" && tokens.size() == 2) {
            array.printArray(tokens[1]);
        }
        else {
            cout << "ERROR" << endl;
        }
        array.saveArraysToFile(filename);
    }
    else if (command[0] == 'F') {
        LinkedListM List;
        List.loadLists(filename);
        if (command == "FCREATE" && tokens.size() == 2) {
            List.createList(tokens[1]);
        }
        else if (command == "FHEAD" && tokens.size() == 3) {
            List.pushHead(tokens[1], tokens[2]);
        }
        else if (command == "FTAIL" && tokens.size() == 3) {
            List.pushTail(tokens[1], tokens[2]);
        }
        else if (command == "FAFTER" && tokens.size() == 4) {
            List.insertAfter(tokens[1], tokens[2], tokens[3]);
        }
        else if (command == "FBEFORE" && tokens.size() == 4) {
            List.insertBefore(tokens[1], tokens[2], tokens[3]);
        }
        else if (command == "FDELVAL" && tokens.size() == 3) {
            List.removeValue(tokens[1], tokens[2]);
        }
        else if (command == "FDELHEAD" && tokens.size() == 2) {
            List.deleteHead(tokens[1]);
        }
        else if (command == "FDELTAIL" && tokens.size() == 2) {
            List.deleteTail(tokens[1]);
        }
        else if (command == "FDELAFTER" && tokens.size() == 3) {
            List.deleteAfter(tokens[1], tokens[2]);
        }
        else if (command == "FDELBEFORE" && tokens.size() == 3) {
            List.deleteBefore(tokens[1], tokens[2]);
        }
        else if (command == "FFIND" && tokens.size() == 3) {
            cout << List.findValue(tokens[1], tokens[2]) << endl;
        }
        else if (command == "FGET" && tokens.size() == 2) {
            List.printList(tokens[1]);
        }
        else if (command == "FREVGET" && tokens.size() == 2) {
            List.printListRev(tokens[1]);
        }
        else {
            cout << "ERROR" << endl;
        }
        List.saveLists(filename);
    }
    else if (command[0] == 'L') {
        DoublyLinkedListM List;
        List.loadLists3(filename);
        if (command == "LCREATE" && tokens.size() == 2) {
            List.createList3(tokens[1]);
        }
        else if (command == "LHEAD" && tokens.size() == 3) {
            List.pushHead3(tokens[1], tokens[2]);
        }
        else if (command == "LTAIL" && tokens.size() == 3) {
            List.pushTail3(tokens[1], tokens[2]);
        }
        else if (command == "LAFTER" && tokens.size() == 4) {
            List.insertAfter3(tokens[1], tokens[2], tokens[3]);
        }
        else if (command == "LBEFORE" && tokens.size() == 4) {
            List.insertBefore3(tokens[1], tokens[2], tokens[3]);
        }
        else if (command == "LDELVAL" && tokens.size() == 3) {
            List.removeValue3(tokens[1], tokens[2]);
        }
        else if (command == "LDELHEAD" && tokens.size() == 2) {
            List.removeHead3(tokens[1]);
        }
        else if (command == "LDELTAIL" && tokens.size() == 2) {
            List.removeTail3(tokens[1]);
        }
        else if (command == "LDELAFTER" && tokens.size() == 3) {
            List.removeAfter3(tokens[1], tokens[2]);
        }
        else if (command == "LDELBEFORE" && tokens.size() == 3) {
            List.removeBefore3(tokens[1], tokens[2]);
        }
        else if (command == "LFIND" && tokens.size() == 3) {
            cout << List.findValue3(tokens[1], tokens[2]) << endl;
        }
        else if (command == "LGET" && tokens.size() == 2) {
            List.printList3(tokens[1]);
        }
        else if (command == "LREVGET" && tokens.size() == 2) {
            List.printListReverse3(tokens[1]);
        }
        else {
            cout << "ERROR" << endl;
        }
        List.saveLists3(filename);
    }
    else if (command[0] == 'S') {
        StackM steck;
        steck.loadS(filename);
        if (command == "SCREATE" && tokens.size() == 2) {
            steck.createStack(tokens[1]);
        }
        else if (command == "SPUSH" && tokens.size() == 3) {
            steck.pushStack(tokens[1], atoi(tokens[2].c_str()));
        }
        else if (command == "SPOP" && tokens.size() == 2) {
            cout << steck.popStack(tokens[1]) << endl;
        }
        else if (command == "SGET" && tokens.size() == 2) {
            steck.printStack(tokens[1]);
        }
        else {
            cout << "ERROR" << endl;
        }
        steck.saveS(filename);
    }
    else if (command[0] == 'Q') {
        QueueM q;
        q.loadQ(filename);
        if (command == "QCREATE" && tokens.size() == 2) {
            q.createQueue(tokens[1]);
        }
        else if (command == "QPUSH" && tokens.size() == 3) {
            q.pushQueue(tokens[1], atoi(tokens[2].c_str()));
        }
        else if (command == "QPOP" && tokens.size() == 2) {
            cout << q.popQueue(tokens[1]) << endl;
        }
        else if (command == "QGET" && tokens.size() == 2) {
            q.printQueue(tokens[1]);
        }
        else {
            cout << "ERROR" << endl;
        }
        q.saveQ(filename);
    }
    else if (command[0] == 'T') {
        BinaryTreeM tree;
        tree.loadTrees(filename);
        if (command == "TCREATE" && tokens.size() == 2) {
            tree.createTree(tokens[1]);
        }
        else if (command == "TINSERT" && tokens.size() == 3) {
            tree.insertAVL(tokens[1], atoi(tokens[2].c_str()));
        }
        else if (command == "TDEL" && tokens.size() == 3) {
            tree.deleteAVL(tokens[1], atoi(tokens[2].c_str()));
        }
        else if (command == "TSEARCH" && tokens.size() == 3) {
            cout << tree.searchAVL(tokens[1], atoi(tokens[2].c_str())) << endl;
        }
        else if (command == "TGET" && tokens.size() == 2) {
            tree.printAVL(tokens[1]);
        }
        else {
            cout << "ERROR" << endl;
        }
        tree.saveTrees(filename);
    }
    return 0;
}