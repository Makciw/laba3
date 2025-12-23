#define BOOST_TEST_MODULE BinaryTreeMTest
#include <boost/test/included/unit_test.hpp>
#include <sstream>
#include <fstream>
#include "Header.h"

BOOST_AUTO_TEST_CASE(ConstructorAndCreateTree)
{
    BinaryTreeM bManager;
    BOOST_CHECK_EQUAL(bManager.findTree("Tree1"), -1);

    bManager.createTree("Tree1");
    BOOST_CHECK_EQUAL(bManager.findTree("Tree1"), 0);

    bManager.createTree("Tree1");

    bManager.createTree("Tree2");
    BOOST_CHECK_EQUAL(bManager.findTree("Tree2"), 1);
}

BOOST_AUTO_TEST_CASE(InsertAndSearch)
{
    BinaryTreeM bManager;
    bManager.createTree("T1");

    bManager.insertAVL("T1", 10);
    bManager.insertAVL("T1", 5);
    bManager.insertAVL("T1", 15);

    BOOST_CHECK_EQUAL(bManager.searchAVL("T1", 10), true);
    BOOST_CHECK_EQUAL(bManager.searchAVL("T1", 5), true);
    BOOST_CHECK_EQUAL(bManager.searchAVL("T1", 15), true);
    BOOST_CHECK_EQUAL(bManager.searchAVL("T1", 20), false);

    bManager.insertAVL("Unknown", 100);
}

BOOST_AUTO_TEST_CASE(DeleteNode)
{
    BinaryTreeM bManager;
    bManager.createTree("T2");

    bManager.insertAVL("T2", 10);
    bManager.insertAVL("T2", 5);
    bManager.insertAVL("T2", 15);

    bManager.deleteAVL("T2", 5);
    BOOST_CHECK_EQUAL(bManager.searchAVL("T2", 5), false);
    BOOST_CHECK_EQUAL(bManager.searchAVL("T2", 10), true);

    bManager.deleteAVL("T2", 100);
}

BOOST_AUTO_TEST_CASE(PrintAndFreeAll)
{
    BinaryTreeM bManager;
    bManager.createTree("PrintTree");

    bManager.insertAVL("PrintTree", 7);
    bManager.insertAVL("PrintTree", 3);
    bManager.insertAVL("PrintTree", 9);

    bManager.printAVL("PrintTree");
    bManager.printAVL("Unknown");

    bManager.freeAllAVLTrees();
    BOOST_CHECK_EQUAL(bManager.findTree("PrintTree"), -1);
}

BOOST_AUTO_TEST_CASE(SerializeDeserializeText)
{
    BinaryTreeM bManager;
    bManager.createTree("TextTree");
    bManager.insertAVL("TextTree", 10);
    bManager.insertAVL("TextTree", 5);
    bManager.insertAVL("TextTree", 15);

    std::stringstream ss;
    bManager.serializeText(ss);

    BinaryTreeM bManager2;
    bManager2.deserializeText(ss);

    BOOST_CHECK_EQUAL(bManager2.searchAVL("TextTree", 10), true);
    BOOST_CHECK_EQUAL(bManager2.searchAVL("TextTree", 5), true);
    BOOST_CHECK_EQUAL(bManager2.searchAVL("TextTree", 15), true);
    BOOST_CHECK_EQUAL(bManager2.searchAVL("TextTree", 20), false);
}

BOOST_AUTO_TEST_CASE(SerializeDeserializeBinary)
{
    BinaryTreeM bManager;
    bManager.createTree("BinTree");
    bManager.insertAVL("BinTree", 8);
    bManager.insertAVL("BinTree", 3);
    bManager.insertAVL("BinTree", 12);

    std::stringstream ss(std::ios::binary | std::ios::in | std::ios::out);
    bManager.serializeBinary(ss);

    BinaryTreeM bManager2;
    ss.seekg(0);
    bManager2.deserializeBinary(ss);

    BOOST_CHECK_EQUAL(bManager2.searchAVL("BinTree", 8), true);
    BOOST_CHECK_EQUAL(bManager2.searchAVL("BinTree", 3), true);
    BOOST_CHECK_EQUAL(bManager2.searchAVL("BinTree", 12), true);
    BOOST_CHECK_EQUAL(bManager2.searchAVL("BinTree", 100), false);
}

BOOST_AUTO_TEST_CASE(SaveLoadToFile)
{
    BinaryTreeM bManager;
    bManager.createTree("FileTree");
    bManager.insertAVL("FileTree", 1);
    bManager.insertAVL("FileTree", 2);
    bManager.insertAVL("FileTree", 3);

    const std::string filename = "test_tree.txt";
    bManager.saveTrees(filename);

    BinaryTreeM bManager2;
    bManager2.loadTrees(filename);

    BOOST_CHECK_EQUAL(bManager2.searchAVL("FileTree", 1), true);
    BOOST_CHECK_EQUAL(bManager2.searchAVL("FileTree", 2), true);
    BOOST_CHECK_EQUAL(bManager2.searchAVL("FileTree", 3), true);

    bManager2.loadTrees("nonexistent.txt");

    std::remove(filename.c_str());
}
