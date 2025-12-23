#define BOOST_TEST_MODULE LinkedListMTest
#include <boost/test/included/unit_test.hpp>
#include <fstream>
#include "Header.h"

BOOST_AUTO_TEST_CASE(ConstructorAndCreateList)
{
    LinkedListM listManager;
    BOOST_CHECK_EQUAL(listManager.findL("Test"), -1);

    listManager.createList("Test");
    BOOST_CHECK_EQUAL(listManager.findL("Test"), 0);

    listManager.createList("Test");
}

BOOST_AUTO_TEST_CASE(PushHeadPushTailAndFindValue)
{
    LinkedListM listManager;
    listManager.createList("A");

    listManager.pushHead("A", "first");
    listManager.pushTail("A", "second");
    listManager.pushTail("A", "third");

    BOOST_CHECK_EQUAL(listManager.findValue("A", "first"), 0);
    BOOST_CHECK_EQUAL(listManager.findValue("A", "second"), 1);
    BOOST_CHECK_EQUAL(listManager.findValue("A", "third"), 2);
    BOOST_CHECK_EQUAL(listManager.findValue("A", "nonexistent"), -1);

    // Некорректный список
    listManager.pushHead("Unknown", "x");
    listManager.pushTail("Unknown", "x");
    BOOST_CHECK_EQUAL(listManager.findValue("Unknown", "x"), -1);
}

BOOST_AUTO_TEST_CASE(InsertBeforeAfterAndRemoveValue)
{
    LinkedListM listManager;
    listManager.createList("B");

    listManager.pushTail("B", "1");
    listManager.pushTail("B", "2");
    listManager.pushTail("B", "3");

    listManager.insertAfter("B", "2", "after2");
    listManager.insertBefore("B", "2", "before2");

    BOOST_CHECK_EQUAL(listManager.findValue("B", "before2"), 1);
    BOOST_CHECK_EQUAL(listManager.findValue("B", "after2"), 3);

    listManager.removeValue("B", "2");
    BOOST_CHECK_EQUAL(listManager.findValue("B", "2"), -1);

    listManager.removeValue("B", "nonexistent");
}

BOOST_AUTO_TEST_CASE(DeleteHeadTailBeforeAfter)
{
    LinkedListM listManager;
    listManager.createList("C");

    listManager.pushTail("C", "a");
    listManager.pushTail("C", "b");
    listManager.pushTail("C", "c");
    listManager.pushTail("C", "d");

    listManager.deleteHead("C");
    BOOST_CHECK_EQUAL(listManager.findValue("C", "a"), -1);

    listManager.deleteTail("C");
    BOOST_CHECK_EQUAL(listManager.findValue("C", "d"), -1);

    listManager.deleteBefore("C", "c");
    BOOST_CHECK_EQUAL(listManager.findValue("C", "b"), -1);

    listManager.deleteAfter("C", "c");
    BOOST_CHECK_EQUAL(listManager.findValue("C", "d"), -1);
}

BOOST_AUTO_TEST_CASE(PrintList)
{
    LinkedListM listManager;
    listManager.createList("D");
    listManager.pushTail("D", "x");
    listManager.pushTail("D", "y");

    listManager.printList("D");
    listManager.printListRev("D");

    listManager.printList("Unknown");
    listManager.printListRev("Unknown");
}

BOOST_AUTO_TEST_CASE(FreeLists)
{
    LinkedListM listManager;
    listManager.createList("E");
    listManager.pushTail("E", "val");

    listManager.freeL();
    BOOST_CHECK_EQUAL(listManager.findL("E"), -1);
}

BOOST_AUTO_TEST_CASE(SerializeDeserializeText)
{
    LinkedListM listManager;
    listManager.createList("TextList");
    listManager.pushTail("TextList", "one");
    listManager.pushTail("TextList", "two\nline");

    std::stringstream ss;
    listManager.serializeText(ss);

    LinkedListM listManager2;
    listManager2.deserializeText(ss);

    BOOST_CHECK_EQUAL(listManager2.findValue("TextList", "one"), 0);
    BOOST_CHECK_EQUAL(listManager2.findValue("TextList", "two\nline"), 1);
}

BOOST_AUTO_TEST_CASE(SerializeDeserializeBinary)
{
    LinkedListM listManager;
    listManager.createList("BinList");
    listManager.pushTail("BinList", "1");
    listManager.pushTail("BinList", "2");

    std::stringstream ss(std::ios::binary | std::ios::in | std::ios::out);
    listManager.serializeBinary(ss);

    LinkedListM listManager2;
    ss.seekg(0);
    listManager2.deserializeBinary(ss);

    BOOST_CHECK_EQUAL(listManager2.findValue("BinList", "1"), 0);
    BOOST_CHECK_EQUAL(listManager2.findValue("BinList", "2"), 1);
}

BOOST_AUTO_TEST_CASE(LoadSaveListsToFile)
{
    LinkedListM listManager;
    listManager.createList("FileList");
    listManager.pushTail("FileList", "alpha");
    listManager.pushTail("FileList", "beta");

    const std::string filename = "test_lists.txt";
    listManager.saveLists(filename);

    LinkedListM listManager2;
    listManager2.loadLists(filename);

    BOOST_CHECK_EQUAL(listManager2.findValue("FileList", "alpha"), 0);
    BOOST_CHECK_EQUAL(listManager2.findValue("FileList", "beta"), 1);

    listManager2.loadLists("nonexistent_file.txt");

    std::remove(filename.c_str());
}
