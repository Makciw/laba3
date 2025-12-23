#define BOOST_TEST_MODULE ArrayMTest
#include <boost/test/included/unit_test.hpp>
#include <fstream>
#include "Header.h"

BOOST_AUTO_TEST_CASE(ConstructorAndCreateArray)
{
    ArrayM arrManager;
    BOOST_CHECK_EQUAL(arrManager.findArray("Test"), -1);

    arrManager.createArray("Test", 2);
    BOOST_CHECK_EQUAL(arrManager.findArray("Test"), 0);

    arrManager.createArray("Test", 2);
}

BOOST_AUTO_TEST_CASE(PushBackAndGetSetArray)
{
    ArrayM arrManager;
    arrManager.createArray("A", 2);

    arrManager.pushBack("A", "first");
    arrManager.pushBack("A", "second");

    arrManager.pushBack("A", "third");

    BOOST_CHECK_EQUAL(arrManager.getArray("A", 0), "first");
    BOOST_CHECK_EQUAL(arrManager.getArray("A", 1), "second");
    BOOST_CHECK_EQUAL(arrManager.getArray("A", 2), "third");

    arrManager.setArray("A", 1, "modified");
    BOOST_CHECK_EQUAL(arrManager.getArray("A", 1), "modified");

    BOOST_CHECK_EQUAL(arrManager.getArray("A", 10), "");
    arrManager.setArray("A", 10, "x");
}

BOOST_AUTO_TEST_CASE(InsertAndRemoveArray)
{
    ArrayM arrManager;
    arrManager.createArray("B", 2);

    arrManager.pushBack("B", "one");
    arrManager.pushBack("B", "two");

    arrManager.insertArray("B", 1, "inserted");
    BOOST_CHECK_EQUAL(arrManager.getArray("B", 1), "inserted");
    BOOST_CHECK_EQUAL(arrManager.lengthArray("B"), 3);

    arrManager.removeArray("B", 1);
    BOOST_CHECK_EQUAL(arrManager.getArray("B", 1), "two");

    arrManager.insertArray("B", -1, "x");
    arrManager.removeArray("B", 10);
}

BOOST_AUTO_TEST_CASE(LengthAndPrintArray)
{
    ArrayM arrManager;
    arrManager.createArray("C", 2);
    arrManager.pushBack("C", "a");
    arrManager.pushBack("C", "b");

    BOOST_CHECK_EQUAL(arrManager.lengthArray("C"), 2);

    BOOST_CHECK_EQUAL(arrManager.lengthArray("Unknown"), -1);
    arrManager.printArray("C");
    arrManager.printArray("Unknown");
}

BOOST_AUTO_TEST_CASE(FreeAllArrays)
{
    ArrayM arrManager;
    arrManager.createArray("D", 2);
    arrManager.pushBack("D", "x");
    arrManager.freeAllArrays();
    BOOST_CHECK_EQUAL(arrManager.lengthArray("D"), -1);
}

BOOST_AUTO_TEST_CASE(SerializeDeserializeText)
{
    ArrayM arrManager;
    arrManager.createArray("TextArray", 2);
    arrManager.pushBack("TextArray", "one");
    arrManager.pushBack("TextArray", "two\nline");

    std::stringstream ss;
    arrManager.serializeText(ss);

    ArrayM arrManager2;
    arrManager2.deserializeText(ss);

    BOOST_CHECK_EQUAL(arrManager2.getArray("TextArray", 0), "one");
    BOOST_CHECK_EQUAL(arrManager2.getArray("TextArray", 1), "two\nline");
}

BOOST_AUTO_TEST_CASE(SerializeDeserializeBinary)
{
    ArrayM arrManager;
    arrManager.createArray("BinArray", 2);
    arrManager.pushBack("BinArray", "1");
    arrManager.pushBack("BinArray", "2");

    std::stringstream ss(std::ios::binary | std::ios::in | std::ios::out);
    arrManager.serializeBinary(ss);

    ArrayM arrManager2;
    ss.seekg(0);
    arrManager2.deserializeBinary(ss);

    BOOST_CHECK_EQUAL(arrManager2.getArray("BinArray", 0), "1");
    BOOST_CHECK_EQUAL(arrManager2.getArray("BinArray", 1), "2");
}

BOOST_AUTO_TEST_CASE(LoadSaveArraysToFile)
{
    ArrayM arrManager;
    arrManager.createArray("FileArray", 2);
    arrManager.pushBack("FileArray", "alpha");
    arrManager.pushBack("FileArray", "beta");

    const std::string filename = "test_arrays.txt";
    arrManager.saveArraysToFile(filename);

    ArrayM arrManager2;
    arrManager2.loadArraysFromFile(filename);

    BOOST_CHECK_EQUAL(arrManager2.getArray("FileArray", 0), "alpha");
    BOOST_CHECK_EQUAL(arrManager2.getArray("FileArray", 1), "beta");

    arrManager2.loadArraysFromFile("nonexistent_file.txt");

    std::remove(filename.c_str());
}
