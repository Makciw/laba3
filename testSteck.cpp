#define BOOST_TEST_MODULE StackMTest
#include <boost/test/included/unit_test.hpp>
#include <fstream>
#include <sstream>
#include "Header.h"

BOOST_AUTO_TEST_CASE(ConstructorAndCreateStack)
{
    StackM sManager;
    BOOST_CHECK_EQUAL(sManager.findStack("TestStack"), -1);

    sManager.createStack("TestStack");
    BOOST_CHECK_EQUAL(sManager.findStack("TestStack"), 0);

    sManager.createStack("TestStack");
}

BOOST_AUTO_TEST_CASE(PushAndPopStack)
{
    StackM sManager;
    sManager.createStack("S1");

    sManager.pushStack("S1", 10);
    sManager.pushStack("S1", 20);
    sManager.pushStack("S1", 30);

    BOOST_CHECK_EQUAL(sManager.popStack("S1"), "30");
    BOOST_CHECK_EQUAL(sManager.popStack("S1"), "20");
    BOOST_CHECK_EQUAL(sManager.popStack("S1"), "10");

    BOOST_CHECK_EQUAL(sManager.popStack("S1"), "");
    BOOST_CHECK_EQUAL(sManager.popStack("Unknown"), "");
}

BOOST_AUTO_TEST_CASE(PrintStackAndFreeAll)
{
    StackM sManager;
    sManager.createStack("S2");
    sManager.pushStack("S2", 1);
    sManager.pushStack("S2", 2);

    sManager.printStack("S2");
    sManager.printStack("Unknown");

    sManager.freeAllStacks();
    BOOST_CHECK_EQUAL(sManager.findStack("S2"), -1);
}

BOOST_AUTO_TEST_CASE(StackOverflow)
{
    StackM sManager;
    sManager.createStack("OverflowS");

    for (int i = 0; i < MAX_SIZE; i++)
        sManager.pushStack("OverflowS", i);

    sManager.pushStack("OverflowS", 999);
}

BOOST_AUTO_TEST_CASE(SerializeDeserializeText)
{
    StackM sManager;
    sManager.createStack("TextS");
    sManager.pushStack("TextS", 5);
    sManager.pushStack("TextS", 10);

    std::stringstream ss;
    sManager.serializeText(ss);

    StackM sManager2;
    sManager2.deserializeText(ss);

    BOOST_CHECK_EQUAL(sManager2.popStack("TextS"), "10");
    BOOST_CHECK_EQUAL(sManager2.popStack("TextS"), "5");
}

BOOST_AUTO_TEST_CASE(SerializeDeserializeBinary)
{
    StackM sManager;
    sManager.createStack("BinS");
    sManager.pushStack("BinS", 100);
    sManager.pushStack("BinS", 200);

    std::stringstream ss(std::ios::binary | std::ios::in | std::ios::out);
    sManager.serializeBinary(ss);

    StackM sManager2;
    ss.seekg(0);
    sManager2.deserializeBinary(ss);

    BOOST_CHECK_EQUAL(sManager2.popStack("BinS"), "200");
    BOOST_CHECK_EQUAL(sManager2.popStack("BinS"), "100");
}

BOOST_AUTO_TEST_CASE(SaveLoadToFile)
{
    StackM sManager;
    sManager.createStack("FileS");
    sManager.pushStack("FileS", 1);
    sManager.pushStack("FileS", 2);

    const std::string filename = "test_stack.txt";
    sManager.saveS(filename);

    StackM sManager2;
    sManager2.loadS(filename);

    BOOST_CHECK_EQUAL(sManager2.popStack("FileS"), "2");
    BOOST_CHECK_EQUAL(sManager2.popStack("FileS"), "1");

    sManager2.loadS("nonexistent.txt");

    std::remove(filename.c_str());
}
