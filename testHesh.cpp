#define BOOST_TEST_MODULE HashTableTest
#include <boost/test/included/unit_test.hpp>
#include "Header.h"
#include <sstream>
#include <fstream>
#include <cstdio>

BOOST_AUTO_TEST_CASE(ConstructorAndInsert) {
    HashTable ht(5);
    BOOST_CHECK(ht.isEmpty());
    BOOST_CHECK_EQUAL(ht.getSize(), 0);
    BOOST_CHECK_EQUAL(ht.getCapacity(), 5);

    ht.insert("key1", "val1");
    ht.insert("key2", "val2");
    BOOST_CHECK_EQUAL(ht.getSize(), 2);

    std::string value;
    BOOST_CHECK(ht.search("key1", value));
    BOOST_CHECK_EQUAL(value, "val1");

    ht.insert("key1", "valNew");
    BOOST_CHECK(ht.search("key1", value));
    BOOST_CHECK_EQUAL(value, "valNew");
}

BOOST_AUTO_TEST_CASE(SearchAndRemove) {
    HashTable ht(3);
    ht.insert("a", "1");
    ht.insert("b", "2");
    ht.insert("c", "3");

    std::string value;
    BOOST_CHECK(ht.search("b", value));
    BOOST_CHECK_EQUAL(value, "2");

    BOOST_CHECK(ht.remove("b"));
    BOOST_CHECK(!ht.search("b", value));
    BOOST_CHECK_EQUAL(ht.getSize(), 2);

    // Удаление несуществующего
    BOOST_CHECK(!ht.remove("notfound"));
}

BOOST_AUTO_TEST_CASE(Rehashing) {
    HashTable ht(2);
    ht.insert("k1", "v1");
    ht.insert("k2", "v2");
    ht.insert("k3", "v3");
    BOOST_CHECK_GE(ht.getCapacity(), 4);

    std::string value;
    BOOST_CHECK(ht.search("k1", value));
    BOOST_CHECK_EQUAL(value, "v1");
    BOOST_CHECK(ht.search("k3", value));
    BOOST_CHECK_EQUAL(value, "v3");
}

BOOST_AUTO_TEST_CASE(SerializeTextDeserializeText) {
    HashTable ht(3);
    ht.insert("key\n1", "val\t1");
    ht.insert("key2", "val\\2");

    std::stringstream ss;
    ht.serializeText(ss);

    HashTable ht2(1);
    ht2.deserializeText(ss);

    std::string value;
    BOOST_CHECK(ht2.search("key\n1", value));
    BOOST_CHECK_EQUAL(value, "val\t1");
    BOOST_CHECK(ht2.search("key2", value));
    BOOST_CHECK_EQUAL(value, "val\\2");
}

BOOST_AUTO_TEST_CASE(SerializeBinaryDeserializeBinary) {
    HashTable ht(2);
    ht.insert("alpha", "1");
    ht.insert("beta", "2");

    std::stringstream ss(std::ios::in | std::ios::out | std::ios::binary);
    ht.serializeBinary(ss);

    HashTable ht2(1);
    ss.seekg(0);
    ht2.deserializeBinary(ss);

    std::string value;
    BOOST_CHECK(ht2.search("alpha", value));
    BOOST_CHECK_EQUAL(value, "1");
    BOOST_CHECK(ht2.search("beta", value));
    BOOST_CHECK_EQUAL(value, "2");
}

BOOST_AUTO_TEST_CASE(PrintAndIsEmpty) {
    HashTable ht(2);
    ht.insert("x", "10");
    ht.insert("y", "20");

    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    ht.print();
    std::cout.rdbuf(old);

    std::string output = buffer.str();
    BOOST_CHECK(output.find("x") != std::string::npos);
    BOOST_CHECK(output.find("y") != std::string::npos);

    HashTable emptyHT(2);
    BOOST_CHECK(emptyHT.isEmpty());
}
