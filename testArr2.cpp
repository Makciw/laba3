#define BOOST_TEST_MODULE DoublyLinkedListMTest
#include <boost/test/included/unit_test.hpp>
#include <fstream>
#include <sstream>
#include "Header.h"

BOOST_AUTO_TEST_CASE(ConstructorAndCreateList)
{
    DoublyLinkedListM listManager;
    BOOST_CHECK_EQUAL(listManager.findL3("Test"), -1);

    listManager.createList3("Test");
    BOOST_CHECK_EQUAL(listManager.findL3("Test"), 0);

    listManager.createList3("Test");
}

BOOST_AUTO_TEST_CASE(PushHeadTailAndFind)
{
    DoublyLinkedListM listManager;
    listManager.createList3("A");

    listManager.pushHead3("A", "first");
    listManager.pushTail3("A", "second");
    listManager.pushTail3("A", "third");

    BOOST_CHECK_EQUAL(listManager.findValue3("A", "first"), 0);
    BOOST_CHECK_EQUAL(listManager.findValue3("A", "second"), 1);
    BOOST_CHECK_EQUAL(listManager.findValue3("A", "third"), 2);
    BOOST_CHECK_EQUAL(listManager.findValue3("A", "nonexistent"), -1);

    // Некорректный список
    listManager.pushHead3("Unknown", "x");
    listManager.pushTail3("Unknown", "x");
    BOOST_CHECK_EQUAL(listManager.findValue3("Unknown", "x"), -1);
}

BOOST_AUTO_TEST_CASE(InsertBeforeAfterAndRemoveValue)
{
    DoublyLinkedListM listManager;
    listManager.createList3("B");

    listManager.pushTail3("B", "1");
    listManager.pushTail3("B", "2");
    listManager.pushTail3("B", "3");

    listManager.insertAfter3("B", "2", "after2");
    listManager.insertBefore3("B", "2", "before2");

    BOOST_CHECK_EQUAL(listManager.findValue3("B", "before2"), 1);
    BOOST_CHECK_EQUAL(listManager.findValue3("B", "after2"), 3);

    listManager.removeValue3("B", "2");
    BOOST_CHECK_EQUAL(listManager.findValue3("B", "2"), -1);
}

BOOST_AUTO_TEST_CASE(RemoveHeadTailBeforeAfter)
{
    DoublyLinkedListM listManager;
    listManager.createList3("C");

    listManager.pushTail3("C", "a");
    listManager.pushTail3("C", "b");
    listManager.pushTail3("C", "c");
    listManager.pushTail3("C", "d");

    listManager.removeHead3("C");
    BOOST_CHECK_EQUAL(listManager.findValue3("C", "a"), -1);

    listManager.removeTail3("C");
    BOOST_CHECK_EQUAL(listManager.findValue3("C", "d"), -1);

    listManager.removeBefore3("C", "c");
    BOOST_CHECK_EQUAL(listManager.findValue3("C", "b"), -1);

    listManager.removeAfter3("C", "c");
    BOOST_CHECK_EQUAL(listManager.findValue3("C", "d"), -1);
}

BOOST_AUTO_TEST_CASE(PrintList)
{
    DoublyLinkedListM listManager;
    listManager.createList3("D");
    listManager.pushTail3("D", "x");
    listManager.pushTail3("D", "y");

    listManager.printList3("D");
    listManager.printListReverse3("D");

    listManager.printList3("Unknown");
    listManager.printListReverse3("Unknown");
}

BOOST_AUTO_TEST_CASE(FreeLists)
{
    DoublyLinkedListM listManager;
    listManager.createList3("E");
    listManager.pushTail3("E", "val");

    listManager.freeL3();
    BOOST_CHECK_EQUAL(listManager.findL3("E"), -1);
}

BOOST_AUTO_TEST_CASE(SerializeDeserializeText)
{
    DoublyLinkedListM listManager;
    listManager.createList3("TextList");
    listManager.pushTail3("TextList", "one");
    listManager.pushTail3("TextList", "two\nline");

    std::stringstream ss;
    listManager.serializeText(ss);

    DoublyLinkedListM listManager2;
    listManager2.deserializeText(ss);

    BOOST_CHECK_EQUAL(listManager2.findValue3("TextList", "one"), 0);
    BOOST_CHECK_EQUAL(listManager2.findValue3("TextList", "two\nline"), 1);
}

BOOST_AUTO_TEST_CASE(SerializeDeserializeBinary)
{
    DoublyLinkedListM listManager;
    listManager.createList3("BinList");
    listManager.pushTail3("BinList", "1");
    listManager.pushTail3("BinList", "2");

    std::stringstream ss(std::ios::binary | std::ios::in | std::ios::out);
    listManager.serializeBinary(ss);

    DoublyLinkedListM listManager2;
    ss.seekg(0);
    listManager2.deserializeBinary(ss);

    BOOST_CHECK_EQUAL(listManager2.findValue3("BinList", "1"), 0);
    BOOST_CHECK_EQUAL(listManager2.findValue3("BinList", "2"), 1);
}

BOOST_AUTO_TEST_CASE(LoadSaveListsToFile)
{
    DoublyLinkedListM listManager;
    listManager.createList3("FileList");
    listManager.pushTail3("FileList", "alpha");
    listManager.pushTail3("FileList", "beta");

    const std::string filename = "test_lists3.txt";
    listManager.saveLists3(filename);

    DoublyLinkedListM listManager2;
    listManager2.loadLists3(filename);

    BOOST_CHECK_EQUAL(listManager2.findValue3("FileList", "alpha"), 0);
    BOOST_CHECK_EQUAL(listManager2.findValue3("FileList", "beta"), 1);

    listManager2.loadLists3("nonexistent_file.txt");

    std::remove(filename.c_str());
}
