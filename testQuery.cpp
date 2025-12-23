#define BOOST_TEST_MODULE QueueMTest
#include <boost/test/included/unit_test.hpp>
#include <fstream>
#include <sstream>
#include "Header.h"

BOOST_AUTO_TEST_CASE(ConstructorAndCreateQueue)
{
    QueueM qManager;
    BOOST_CHECK_EQUAL(qManager.findQueue("TestQueue"), -1);

    qManager.createQueue("TestQueue");
    BOOST_CHECK_EQUAL(qManager.findQueue("TestQueue"), 0);

    qManager.createQueue("TestQueue");
}

BOOST_AUTO_TEST_CASE(PushAndPopQueue)
{
    QueueM qManager;
    qManager.createQueue("Q1");

    qManager.pushQueue("Q1", 10);
    qManager.pushQueue("Q1", 20);
    qManager.pushQueue("Q1", 30);

    BOOST_CHECK_EQUAL(qManager.popQueue("Q1"), "10");
    BOOST_CHECK_EQUAL(qManager.popQueue("Q1"), "20");
    BOOST_CHECK_EQUAL(qManager.popQueue("Q1"), "30");

    BOOST_CHECK_EQUAL(qManager.popQueue("Q1"), "");
    BOOST_CHECK_EQUAL(qManager.popQueue("Unknown"), "");
}

BOOST_AUTO_TEST_CASE(PrintQueueAndFreeAll)
{
    QueueM qManager;
    qManager.createQueue("Q2");
    qManager.pushQueue("Q2", 1);
    qManager.pushQueue("Q2", 2);

    qManager.printQueue("Q2");
    qManager.printQueue("Unknown");

    qManager.freeAllQueues();
    BOOST_CHECK_EQUAL(qManager.findQueue("Q2"), -1);
}

BOOST_AUTO_TEST_CASE(QueueOverflow)
{
    QueueM qManager;
    qManager.createQueue("OverflowQ");

    for (int i = 0; i < MAX_SIZE; i++)
        qManager.pushQueue("OverflowQ", i);

    qManager.pushQueue("OverflowQ", 999);
}

BOOST_AUTO_TEST_CASE(SerializeDeserializeText)
{
    QueueM qManager;
    qManager.createQueue("TextQ");
    qManager.pushQueue("TextQ", 5);
    qManager.pushQueue("TextQ", 10);

    std::stringstream ss;
    qManager.serializeText(ss);

    QueueM qManager2;
    qManager2.deserializeText(ss);

    BOOST_CHECK_EQUAL(qManager2.popQueue("TextQ"), "5");
    BOOST_CHECK_EQUAL(qManager2.popQueue("TextQ"), "10");
}

BOOST_AUTO_TEST_CASE(SerializeDeserializeBinary)
{
    QueueM qManager;
    qManager.createQueue("BinQ");
    qManager.pushQueue("BinQ", 100);
    qManager.pushQueue("BinQ", 200);

    std::stringstream ss(std::ios::binary | std::ios::in | std::ios::out);
    qManager.serializeBinary(ss);

    QueueM qManager2;
    ss.seekg(0);
    qManager2.deserializeBinary(ss);

    BOOST_CHECK_EQUAL(qManager2.popQueue("BinQ"), "100");
    BOOST_CHECK_EQUAL(qManager2.popQueue("BinQ"), "200");
}

BOOST_AUTO_TEST_CASE(SaveLoadToFile)
{
    QueueM qManager;
    qManager.createQueue("FileQ");
    qManager.pushQueue("FileQ", 1);
    qManager.pushQueue("FileQ", 2);

    const std::string filename = "test_queue.txt";
    qManager.saveQ(filename);

    QueueM qManager2;
    qManager2.loadQ(filename);

    BOOST_CHECK_EQUAL(qManager2.popQueue("FileQ"), "1");
    BOOST_CHECK_EQUAL(qManager2.popQueue("FileQ"), "2");

    qManager2.loadQ("nonexistent.txt");

    std::remove(filename.c_str());
}
