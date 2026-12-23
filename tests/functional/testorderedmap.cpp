#include <QtTest/QtTest>
#include <QString>
#include <QDebug>

#include <algorithm>
#include <iterator>
#include <numeric>
#include <type_traits>
#include <vector>

#include "orderedmap.h"

class TestOrderedMap: public QObject
{
    Q_OBJECT

private slots:

    void initializerListCtorTest();
    void containsTest();
    void clearSizeCountTest();
    void sizeTypeTest();
    void keyAndMappedTypeTest();
    void emptyAndIsEmptyTest();
    void removeTest();
    void orderTest();
    void takeTest();
    void valueTest();
    void valuesTest();
    void singleKeyMultipleValuesTest();
    void copyConstructorTest();
    void opAssignTest();
    void moveConstructorTest();
    void opMoveAssignTest();
    void moveAssignFromNamedMapTest();
    void iteratorsAfterMoveTest();
    void opEqualityTest();
    void opInequalityTest();
    void equalMapsWithDifferentHistoryTest();
    void opSqrBracesTest();

    // Iterator tests
    void insertTest();
    void insertKeyFromOwnIteratorTest();
    void beginTest();
    void endTest();
    void findTest();
    void eraseTest();
    void eraseEndTest();
    void iterationOrderTest();
    void rangeForTest();
    void iteratorOperatorsTest();
    void iteratorTraitsTest();
    void iteratorArrowAndDecrementTest();
    void stdAlgorithmsTest();
    void noexceptMoveTest();
    void movedFromMapIsEmptyTest();
    void emptyBracesTest();
    void mixedIteratorComparisonTest();
    void reverseIterationTest();
    void eraseConstIteratorTest();
    void iteratorAndReferenceStabilityTest();
    void copyIsIndependentTest();
};

void TestOrderedMap::initializerListCtorTest()
{
    OrderedMap<int, QString> om = {std::make_pair<int, QString>(0, QString("0")),
                                   std::make_pair<int, QString>(1, QString("1"))};
    QVERIFY(om.contains(0));
    QVERIFY(om.contains(1));
    QVERIFY(om.value(0) == QString("0"));
    QVERIFY(om.value(1) == QString("1"));

}

void TestOrderedMap::containsTest()
{
    OrderedMap<int, QString> om;
    om.insert(0,QString("0"));
    om.insert(1,QString("1"));
    om.insert(2,QString("2"));

    QVERIFY(om.contains(0));
    QVERIFY(!om.contains(4));
}

void TestOrderedMap::clearSizeCountTest()
{
    OrderedMap<int, int> om;
    om.insert(0,0);
    om.insert(1,1);
    om.insert(2,2);

    QVERIFY(om.size() == 3);
    QVERIFY(om.count() == 3);

    om.remove(2);
    om.remove(0);

    QVERIFY(om.size() == 1);
    QVERIFY(om.count() == 1);

    om.clear();

    QVERIFY(om.size() == 0);
    QVERIFY(om.count() == 0);
}

void TestOrderedMap::sizeTypeTest()
{
    typedef OrderedMap<int, int> Map;
    typedef QHash<int, int> Hash;

    QVERIFY((std::is_same<Map::size_type, Hash::size_type>::value));
    QVERIFY((std::is_same<decltype(Map().size()), decltype(Hash().size())>::value));
    QVERIFY((std::is_same<decltype(Map().count()), decltype(Hash().count())>::value));
}

void TestOrderedMap::keyAndMappedTypeTest()
{
    typedef OrderedMap<QString, int> Map;

    QVERIFY((std::is_same<Map::key_type, QString>::value));
    QVERIFY((std::is_same<Map::mapped_type, int>::value));
    QVERIFY((std::is_same<Map::key_type, QHash<QString, int>::key_type>::value));
    QVERIFY((std::is_same<Map::mapped_type, QHash<QString, int>::mapped_type>::value));
}

void TestOrderedMap::emptyAndIsEmptyTest()
{
    OrderedMap<int, int> om;

    QVERIFY(om.empty());
    QVERIFY(om.isEmpty());

    om.insert(0,0);
    om.insert(1,1);
    om.insert(2,2);

    QVERIFY(!om.empty());
    QVERIFY(!om.isEmpty());

    om.clear();
    QVERIFY(om.empty());
    QVERIFY(om.isEmpty());
}

void TestOrderedMap::removeTest()
{
    OrderedMap<QString, int> om;
    om.insert(QString("1"),1);
    om.insert(QString("2"),2);
    om.insert(QString("3"),3);

    int result = om.remove(QString("2"));

    QVERIFY(result == 1);
    QVERIFY(!om.contains(QString("2")));

    result = om.remove(QString("4"));

    QVERIFY(result == 0);
}

void TestOrderedMap::orderTest()
{
    OrderedMap<int, int> om, om2;
    om.insert(2,2);
    om.insert(1,1);
    om.insert(0,0);
    om.remove(1);
    om.insert(3,3);
    om.insert(1,1);
    om.remove(3);
    om.remove(2);
    om.insert(5,5);
    om.remove(1);
    om.insert(6,6);

    int ans[] = {0, 5, 6};
    int i = 0;
    for (int k : om.keys()) {
        QVERIFY(k == ans[i++]);
    }

    om2.insert(1,1);
    om2.insert(2,2);
    om2.insert(1,1);

    int ans2[] = {2, 1};
    i = 0;

    for (int k : om2.keys()) {
        QVERIFY(k == ans2[i++]);
    }
}

void TestOrderedMap::takeTest()
{
    OrderedMap<int, int> om;
    om.insert(1,1);
    om.insert(2,2);
    om.insert(3,3);

    int result = om.take(1);

    QVERIFY(result == 1);
    QVERIFY(om.size() == 2);
}

void TestOrderedMap::valueTest()
{
    OrderedMap<int, int> om;
    om.insert(0,0);
    om.insert(1,1);
    om.insert(2,2);

    QVERIFY(om.value(1) == 1);
    QVERIFY(om.value(0) == 0);
    QVERIFY(om.value(2) == 2);

    // overwrite with different values
    om.insert(0, 10);
    om.insert(2, 20);

    QVERIFY(om.value(1) == 1);
    QVERIFY(om.value(0) == 10);
    QVERIFY(om.value(2) == 20);
}

void TestOrderedMap::valuesTest()
{
    OrderedMap<int, int> om;
    om.insert(6,6);
    om.insert(1,1);
    om.insert(0,0);
    om.remove(1);
    om.insert(3,3);
    om.insert(1,1);
    om.remove(0);
    om.insert(5,5);
    om.remove(6);
    om.insert(6,6);

    int ans[] = {3, 1, 5, 6};
    int i = 0;

    for (int v : om.values()) {
        QVERIFY(v == ans[i++]);
    }
}

void TestOrderedMap::singleKeyMultipleValuesTest()
{
    OrderedMap<int, int> om;
    for (int i=0; i<10; i++) {
        om.insert(1, i);
    }
    // only last value is retained
    QVERIFY(om.value(1) == 9);
}

void TestOrderedMap::copyConstructorTest()
{
    OrderedMap<int, int> om1;
    om1.insert(3,3);
    om1.insert(2,2);
    om1.insert(1,1);

    OrderedMap<int, int> om2(om1);

    QVERIFY(om1.size() == 3);
    QVERIFY(om1.keys().size() == 3);
    QVERIFY(om1.value(3) == 3);
    QVERIFY(om1.value(2) == 2);
    QVERIFY(om1.value(1) == 1);

    QVERIFY(om2.size() == 3);
    QVERIFY(om2.keys().size() == 3);
    QVERIFY(om2.value(3) == 3);
    QVERIFY(om2.value(2) == 2);
    QVERIFY(om2.value(1) == 1);

    om2.remove(2);
    QVERIFY(om2.size() == 2);
    QVERIFY(om2.keys().size() == 2);
    QVERIFY(om2.value(3) == 3);
    QVERIFY(om2.value(2) == 0); // default constructed value
    QVERIFY(om2.value(1) == 1);
    QVERIFY(om1.size() == 3);
    QVERIFY(om1.keys().size() == 3);
    QVERIFY(om1.value(3) == 3);
    QVERIFY(om1.value(2) == 2);
    QVERIFY(om1.value(1) == 1);

    om2.remove(1);
    QVERIFY(om2.size() == 1);
    QVERIFY(om2.keys().size() == 1);
    QVERIFY(om2.value(3) == 3);
    QVERIFY(om2.value(2) == 0); // default constructed value
    QVERIFY(om2.value(1) == 0); // default constructed value
    QVERIFY(om1.size() == 3);
    QVERIFY(om1.keys().size() == 3);
    QVERIFY(om1.value(3) == 3);
    QVERIFY(om1.value(2) == 2);
    QVERIFY(om1.value(1) == 1);

    om1.remove(3);
    QVERIFY(om1.size() == 2);
    QVERIFY(om1.keys().size() == 2);
    QVERIFY(om1.value(3) == 0);
    QVERIFY(om1.value(2) == 2); // default constructed value
    QVERIFY(om1.value(1) == 1); // default constructed value
    QVERIFY(om2.size() == 1);
    QVERIFY(om2.value(3) == 3);
    QVERIFY(om2.keys().size() == 1);

    om1.insert(4,4);
    om2.insert(5,5);

    int om1_ans[] = { 2, 1, 4};
    int om2_ans[] = { 3, 5};

    int i = 0;
    for (int v : om1.values()) {
        QVERIFY(v == om1_ans[i++]);
    }
    i = 0;
    for (int v : om2.values()) {
        QVERIFY(v == om2_ans[i++]);
    }
}

OrderedMap<int, int> genRValue()
{
    OrderedMap<int, int> om1;
    om1.insert(3,3);
    om1.insert(2,2);
    om1.insert(1,1);
    return om1;
}

void TestOrderedMap::moveConstructorTest()
{
    OrderedMap<int, int> om2(genRValue());

    QVERIFY(om2.size() == 3);
    QVERIFY(om2.keys().size() == 3);
    QVERIFY(om2.value(3) == 3);
    QVERIFY(om2.value(2) == 2);
    QVERIFY(om2.value(1) == 1);

    om2.remove(2);
    QVERIFY(om2.size() == 2);
    QVERIFY(om2.keys().size() == 2);
    QVERIFY(om2.value(3) == 3);
    QVERIFY(om2.value(2) == 0); // default constructed value
    QVERIFY(om2.value(1) == 1);
}

void TestOrderedMap::opMoveAssignTest()
{
    OrderedMap<int, int> om2;
    om2 = genRValue();

    QVERIFY(om2.size() == 3);
    QVERIFY(om2.keys().size() == 3);
    QVERIFY(om2.value(3) == 3);
    QVERIFY(om2.value(2) == 2);
    QVERIFY(om2.value(1) == 1);

    om2.remove(2);
    QVERIFY(om2.size() == 2);
    QVERIFY(om2.keys().size() == 2);
    QVERIFY(om2.value(3) == 3);
    QVERIFY(om2.value(2) == 0); // default constructed value
    QVERIFY(om2.value(1) == 1);
}

void TestOrderedMap::moveAssignFromNamedMapTest()
{
    OrderedMap<int, int> *source = new OrderedMap<int, int>(genRValue());
    OrderedMap<int, int> target;
    target = std::move(*source);

    // the moved-from map must stay usable
    source->insert(4, 4);
    source->remove(4);
    delete source;

    QCOMPARE(target.remove(2), 1);
    QCOMPARE(target.keys(), QList<int>() << 3 << 1);
}

void TestOrderedMap::iteratorsAfterMoveTest()
{
    OrderedMap<int, QString> source;
    source.insert(1, QString("one"));
    source.insert(2, QString("two"));
    OrderedMap<int, QString>::Iterator it = source.begin();

    OrderedMap<int, QString> moveConstructed(std::move(source));
    QCOMPARE(it.key(), 1);
    QCOMPARE(it.value(), QString("one"));

    OrderedMap<int, QString> moveAssigned;
    moveAssigned.insert(3, QString("three"));
    moveAssigned = std::move(moveConstructed);
    QCOMPARE(it.key(), 1);
    QCOMPARE(it.value(), QString("one"));

    it.value() = QString("uno");
    QCOMPARE(moveAssigned.value(1), QString("uno"));
    ++it;
    QCOMPARE(it.value(), QString("two"));
}

void TestOrderedMap::opAssignTest()
{
    OrderedMap<int, int> om1, om2;
    om1.insert(3,3);
    om1.insert(2,2);
    om1.insert(1,1);

    om2 = om1;

    QVERIFY(om1.size() == 3);
    QVERIFY(om1.keys().size() == 3);
    QVERIFY(om1.value(3) == 3);
    QVERIFY(om1.value(2) == 2);
    QVERIFY(om1.value(1) == 1);

    QVERIFY(om2.size() == 3);
    QVERIFY(om2.keys().size() == 3);
    QVERIFY(om2.value(3) == 3);
    QVERIFY(om2.value(2) == 2);
    QVERIFY(om2.value(1) == 1);

    om2.remove(2);
    QVERIFY(om2.size() == 2);
    QVERIFY(om2.keys().size() == 2);
    QVERIFY(om2.value(3) == 3);
    QVERIFY(om2.value(2) == 0); // default constructed value
    QVERIFY(om2.value(1) == 1);
    QVERIFY(om1.size() == 3);
    QVERIFY(om1.keys().size() == 3);
    QVERIFY(om1.value(3) == 3);
    QVERIFY(om1.value(2) == 2);
    QVERIFY(om1.value(1) == 1);

    om2.remove(1);
    QVERIFY(om2.size() == 1);
    QVERIFY(om2.keys().size() == 1);
    QVERIFY(om2.value(3) == 3);
    QVERIFY(om2.value(2) == 0); // default constructed value
    QVERIFY(om2.value(1) == 0); // default constructed value
    QVERIFY(om1.size() == 3);
    QVERIFY(om1.keys().size() == 3);
    QVERIFY(om1.value(3) == 3);
    QVERIFY(om1.value(2) == 2);
    QVERIFY(om1.value(1) == 1);

    om1.remove(3);
    QVERIFY(om1.size() == 2);
    QVERIFY(om1.keys().size() == 2);
    QVERIFY(om1.value(3) == 0);
    QVERIFY(om1.value(2) == 2); // default constructed value
    QVERIFY(om1.value(1) == 1); // default constructed value
    QVERIFY(om2.size() == 1);
    QVERIFY(om2.value(3) == 3);
    QVERIFY(om2.keys().size() == 1);

    om1.insert(4,4);
    om2.insert(5,5);

    int om1_ans[] = { 2, 1, 4};
    int om2_ans[] = { 3, 5};

    int i = 0;
    for (int v : om1.values()) {
        QVERIFY(v == om1_ans[i++]);
    }
    i = 0;
    for (int v : om2.values()) {
        QVERIFY(v == om2_ans[i++]);
    }
}

void TestOrderedMap::opEqualityTest()
{
    OrderedMap<int, int> om1, om2, om3;
    om1.insert(3,3);
    om1.insert(2,2);
    om1.insert(1,1);

    om2.insert(3,3);
    om2.insert(2,2);
    om2.insert(1,1);

    QVERIFY(om1 == om2);

    om3.insert(3,3);
    om3.insert(1,1);
    om3.insert(2,2);
    om3.remove(1);
    om3.insert(1,1);

    QVERIFY(om1 == om3);
}

void TestOrderedMap::opInequalityTest()
{
    OrderedMap<int, int> om1, om2;
    om1.insert(3,3);
    om1.insert(2,2);
    om1.insert(1,1);

    om2.insert(1,1);
    om2.insert(2,2);
    om2.insert(3,3);

    QVERIFY(om1 != om2);
    QVERIFY(!(om1 == om2));

    OrderedMap<int, int> om3, om4;
    om3.insert(1,1);
    om3.insert(2,2);

    om4.insert(1,1);
    om4.insert(2,3);

    QVERIFY(om3 != om4);
    QVERIFY(!(om3 == om4));

    om4.insert(2,2);

    QVERIFY(om3 == om4);
    QVERIFY(!(om3 != om4));

    om4.insert(3,3);

    QVERIFY(om3 != om4);
    QVERIFY(!(om3 == om4));
}

void TestOrderedMap::equalMapsWithDifferentHistoryTest()
{
    const int keyCount = 200;
    OrderedMap<QString, int> om1, om2;

    // om2's hash table grows large and shrinks again before the real keys go in
    for (int i = 0; i < 5000; i++) {
        om2.insert(QString("temp-%1").arg(i), i);
    }
    for (int i = 0; i < 5000; i++) {
        om2.remove(QString("temp-%1").arg(i));
    }

    for (int i = 0; i < keyCount; i++) {
        om1.insert(QString("key-%1").arg(i), i);
        om2.insert(QString("key-%1").arg(i), i);
    }

    QCOMPARE(om1.keys(), om2.keys());
    QCOMPARE(om1.values(), om2.values());
    QVERIFY(om1 == om2);
    QVERIFY(!(om1 != om2));
}

void TestOrderedMap::opSqrBracesTest()
{
    OrderedMap<QString, QString> om;
    om.insert(QString("1"),QString("1"));
    om.insert(QString("2"),QString("2"));
    om.insert(QString("3"),QString("3"));

    const QString &result = om[QString("2")];

    QVERIFY(result == QString("2"));

    QString &modResult = om[QString("3")];
    modResult.append("3");

    QVERIFY(om.value(QString("3")) == QString("33"));

    const QString &invalidResult = om[QString("4")];

    QVERIFY(invalidResult.isEmpty());
    QVERIFY(om.size() == 4);
}

void TestOrderedMap::insertTest()
{
    OrderedMap<int, QString> om;
    OrderedMap<int, QString>::Iterator it = om.insert(1, QString::number(1));

    QVERIFY(it.key() == 1);
    QVERIFY(it.value() == QString::number(1));

    OrderedMap<int, QString>::Iterator it2 = om.insert(2, QString::number(2));

    QVERIFY(it2.key() == 2);
    QVERIFY(it2.value() == QString::number(2));
}

void TestOrderedMap::insertKeyFromOwnIteratorTest()
{
    OrderedMap<QString, QString> om;
    om.insert(QString("a"), QString("1"));
    om.insert(QString("b"), QString("2"));

    // key and value are references to data owned by the map itself
    OrderedMap<QString, QString>::Iterator it = om.begin();
    om.insert(it.key(), it.value());

    QCOMPARE(om.keys(), QList<QString>() << "b" << "a");
    QCOMPARE(om.value(QString("a")), QString("1"));
}

void TestOrderedMap::beginTest()
{
    OrderedMap<QString, QString> om;
    om.insert(QString("1"),QString("1"));
    om.insert(QString("2"),QString("2"));
    om.insert(QString("3"),QString("3"));

    OrderedMap<QString, QString>::Iterator it  = om.begin();

    QVERIFY(it.key() == QString("1"));
    QVERIFY(it.value() == QString("1"));
}

void TestOrderedMap::endTest()
{
    OrderedMap<QString, QString> om;
    om.insert(QString("1"),QString("1"));
    om.insert(QString("2"),QString("2"));
    om.insert(QString("3"),QString("3"));

    OrderedMap<QString, QString>::Iterator it = om.end();
    --it;

    QVERIFY(it.key() == QString("3"));
    QVERIFY(it.value() == QString("3"));
}

void TestOrderedMap::findTest()
{
    OrderedMap<QString, QString> om;
    om.insert(QString("1"),QString("one"));
    om.insert(QString("2"),QString("two"));
    om.insert(QString("3"),QString("three"));

    OrderedMap<QString, QString>::Iterator it = om.find(QString("2"));

    QVERIFY(it.key() == QString("2"));
    QVERIFY(it.value() == QString("two"));

    it = om.find(QString("4"));

    QVERIFY(it == om.end());
}

void TestOrderedMap::eraseTest()
{
    OrderedMap<int, int> om;
    om.insert(3,3);
    om.insert(2,2);
    om.insert(1,1);

    OrderedMap<int, int>::Iterator it = om.erase(om.find(2));

    QVERIFY(!om.contains(2));
    QVERIFY(it.key() == 1);
    QVERIFY(it.value() == 1);

    it = om.erase(om.find(1));

    QVERIFY(!om.contains(1));
    QVERIFY(it == om.end());
}

void TestOrderedMap::eraseEndTest()
{
    OrderedMap<int, int> om;

    QVERIFY(om.erase(om.end()) == om.end());
    QVERIFY(om.isEmpty());

    om.insert(2,2);
    om.insert(1,1);

    QVERIFY(om.erase(om.end()) == om.end());
    QCOMPARE(om.keys(), QList<int>() << 2 << 1);
}

void TestOrderedMap::iterationOrderTest()
{
    OrderedMap<int, int> om;
    om.insert(3,3);
    om.insert(2,2);
    om.insert(1,1);

    int ans[] = {3, 2, 1};
    OrderedMap<int, int>::Iterator it = om.begin();

    int counter = 0;
    while(it != om.end()) {
        QVERIFY(it.key() == ans[counter]);
        QVERIFY(it.value() == ans[counter]);
        QVERIFY(*it == ans[counter]);

        counter++;
        it++;
    }

    while(it != om.begin()) {
        counter--;
        it--;
        QVERIFY(it.key() == ans[counter]);
        QVERIFY(it.value() == ans[counter]);
        QVERIFY(*it == ans[counter]);
    }
}

void TestOrderedMap::rangeForTest()
{
    OrderedMap<int, int> om;
    om.insert(3,3);
    om.insert(2,2);
    om.insert(1,1);

    int ans[] = {3, 2, 1};

    int counter = 0;
    for (int value : om) {
        QVERIFY(value == ans[counter]);
        counter++;
    }
}

void TestOrderedMap::iteratorOperatorsTest()
{
    OrderedMap<int, QString> om;
    om.insert(1,QString("1"));
    om.insert(2,QString("2"));
    om.insert(3,QString("3"));
    om.insert(4,QString("4"));
    om.insert(5,QString("5"));
    om.insert(6,QString("6"));

    OrderedMap<int, QString>::Iterator it = om.begin();

    // Iterator tests
    QVERIFY(it.key() == 1);
    QVERIFY(it.value() == QString("1"));
    QVERIFY(*it == QString("1"));

    OrderedMap<int, QString>::Iterator it2 = it + 2;

    QVERIFY(it2.key() == 3);
    QVERIFY(it2.value() == QString("3"));

    OrderedMap<int, QString>::Iterator it3 = it2 - 1;

    QVERIFY(it3.key() == 2);
    QVERIFY(it3.value() == QString("2"));

    it += 2;

    QVERIFY(it.key() == 3);
    QVERIFY(it.value() == QString("3"));

    it -= 1;

    QVERIFY(it.key() == 2);
    QVERIFY(it.value() == QString("2"));

    OrderedMap<int, QString>::Iterator it4 = it++;

    QVERIFY(it4.key() == 2);
    QVERIFY(it4.value() == QString("2"));
    QVERIFY(it.key() == 3);
    QVERIFY(it.value() == QString("3"));

    OrderedMap<int, QString>::Iterator it5 = ++it;

    QVERIFY(it5.key() == 4);
    QVERIFY(it5.value() == QString("4"));
    QVERIFY(it.key() == 4);
    QVERIFY(it.value() == QString("4"));

    OrderedMap<int, QString>::Iterator it6 = it--;

    QVERIFY(it6.key() == 4);
    QVERIFY(it6.value() == QString("4"));
    QVERIFY(it.key() == 3);
    QVERIFY(it.value() == QString("3"));

    OrderedMap<int, QString>::Iterator it7 = --it;

    QVERIFY(it7.key() == 2);
    QVERIFY(it7.value() == QString("2"));
    QVERIFY(it.key() == 2);
    QVERIFY(it.value() == QString("2"));

    QVERIFY(it != it2);
    QVERIFY(it == it3);

    QString &ref = it.value();
    ref.append("two");
    QVERIFY(om.value(2) == QString("2two"));
    // Reset value back to original
    ref = "2";

    // Const iterator
    OrderedMap<int, QString>::ConstIterator cit = om.begin();
    QVERIFY(cit.key() == 1);
    QVERIFY(cit.value() == QString("1"));
    QVERIFY(*cit == QString("1"));

    OrderedMap<int, QString>::ConstIterator cit2 = cit + 2;

    QVERIFY(cit2.key() == 3);
    QVERIFY(cit2.value() == QString("3"));

    OrderedMap<int, QString>::ConstIterator cit3 = cit2 - 1;


    QVERIFY(cit3.key() == 2);
    QVERIFY(cit3.value() == QString("2"));

    cit += 2;

    QVERIFY(cit.key() == 3);
    QVERIFY(cit.value() == QString("3"));

    cit -= 1;

    QVERIFY(cit.key() == 2);
    QVERIFY(cit.value() == QString("2"));

    OrderedMap<int, QString>::ConstIterator cit4 = cit++;

    QVERIFY(cit4.key() == 2);
    QVERIFY(cit4.value() == QString("2"));
    QVERIFY(cit.key() == 3);
    QVERIFY(cit.value() == QString("3"));

    OrderedMap<int, QString>::ConstIterator cit5 = ++cit;

    QVERIFY(cit5.key() == 4);
    QVERIFY(cit5.value() == QString("4"));
    QVERIFY(cit.key() == 4);
    QVERIFY(cit.value() == QString("4"));

    OrderedMap<int, QString>::ConstIterator cit6 = cit--;

    QVERIFY(cit6.key() == 4);
    QVERIFY(cit6.value() == QString("4"));
    QVERIFY(cit.key() == 3);
    QVERIFY(cit.value() == QString("3"));

    OrderedMap<int, QString>::ConstIterator cit7 = --cit;

    QVERIFY(cit7.key() == 2);
    QVERIFY(cit7.value() == QString("2"));
    QVERIFY(cit.key() == 2);
    QVERIFY(cit.value() == QString("2"));

    QVERIFY(cit != cit2);
    QVERIFY(cit == cit3);

    OrderedMap<int, QString>::ConstIterator cit8(it7);
    QVERIFY(cit8.key() == it7.key());
    QVERIFY(cit8.value() == it7.value());
}

void TestOrderedMap::iteratorAndReferenceStabilityTest()
{
    OrderedMap<QString, QString> om;
    om.insert(QString("first"), QString("1"));
    om.insert(QString("kept"), QString("2"));

    OrderedMap<QString, QString>::Iterator it = om.find(QString("kept"));
    QString &ref = om[QString("kept")];

    // Many inserts make the hash table grow and rehash several times
    for (int i = 0; i < 10000; i++) {
        om.insert(QString("other-%1").arg(i), QString::number(i));
    }
    QCOMPARE(it.key(), QString("kept"));
    QCOMPARE(it.value(), QString("2"));
    QCOMPARE(ref, QString("2"));

    for (int i = 0; i < 10000; i++) {
        om.remove(QString("other-%1").arg(i));
    }
    om.remove(QString("first"));
    QCOMPARE(it.value(), QString("2"));
    QCOMPARE(ref, QString("2"));

    // Inserting the same key again moves the entry to the end, in the same node
    om.insert(QString("last"), QString("3"));
    om.insert(QString("kept"), QString("4"));
    QCOMPARE(om.keys(), QList<QString>() << "last" << "kept");
    QCOMPARE(it.value(), QString("4"));
    QCOMPARE(ref, QString("4"));
    QVERIFY(it == om.find(QString("kept")));
    QVERIFY(it + 1 == om.end());

    ref = QString("5");
    QCOMPARE(om.value(QString("kept")), QString("5"));
}

void TestOrderedMap::copyIsIndependentTest()
{
    OrderedMap<QString, int> original;
    original.insert(QString("a"), 1);
    int &ref = original[QString("a")];

    OrderedMap<QString, int> copy(original);
    OrderedMap<QString, int> assigned;
    assigned = original;

    // A write through an old reference must not reach the copies
    ref = 99;
    original.insert(QString("b"), 2);

    QCOMPARE(original.value(QString("a")), 99);
    QCOMPARE(copy.value(QString("a")), 1);
    QCOMPARE(assigned.value(QString("a")), 1);
    QCOMPARE(int(copy.size()), 1);
    QCOMPARE(int(assigned.size()), 1);
}

void TestOrderedMap::iteratorTraitsTest()
{
    typedef std::iterator_traits<OrderedMap<int, QString>::iterator> Traits;
    typedef std::iterator_traits<OrderedMap<int, QString>::const_iterator> ConstTraits;

    QVERIFY((std::is_same<Traits::iterator_category, std::bidirectional_iterator_tag>::value));
    QVERIFY((std::is_same<Traits::value_type, QString>::value));
    QVERIFY((std::is_same<Traits::difference_type, std::ptrdiff_t>::value));
    QVERIFY((std::is_same<Traits::pointer, QString *>::value));
    QVERIFY((std::is_same<Traits::reference, QString &>::value));

    QVERIFY((std::is_same<ConstTraits::iterator_category, std::bidirectional_iterator_tag>::value));
    QVERIFY((std::is_same<ConstTraits::value_type, QString>::value));
    QVERIFY((std::is_same<ConstTraits::difference_type, std::ptrdiff_t>::value));
    QVERIFY((std::is_same<ConstTraits::pointer, const QString *>::value));
    QVERIFY((std::is_same<ConstTraits::reference, const QString &>::value));
}

void TestOrderedMap::iteratorArrowAndDecrementTest()
{
    OrderedMap<int, QString> om;
    om.insert(1, QString("one"));
    om.insert(2, QString("three"));

    OrderedMap<int, QString>::iterator it = om.begin();
    QCOMPARE(int(it->size()), 3);
    it->append(QString("!"));
    QCOMPARE(om.value(1), QString("one!"));

    // Prefix decrement returns the iterator itself, like prefix increment
    it = om.end();
    QVERIFY(&(--it) == &it);
    QCOMPARE(it.key(), 2);
    QCOMPARE((--it).key(), 1);
    QVERIFY(it == om.begin());

    const OrderedMap<int, QString> &constOm = om;
    OrderedMap<int, QString>::const_iterator cit = constOm.begin();
    QCOMPARE(int(cit->size()), 4);

    cit = constOm.end();
    QVERIFY(&(--cit) == &cit);
    QCOMPARE(cit.key(), 2);
    QCOMPARE((--cit).key(), 1);
    QVERIFY(cit == constOm.begin());
}

static bool isEven(int value)
{
    return value % 2 == 0;
}

void TestOrderedMap::stdAlgorithmsTest()
{
    OrderedMap<QString, int> om;
    om.insert(QString("c"), 3);
    om.insert(QString("a"), 1);
    om.insert(QString("d"), 4);
    om.insert(QString("b"), 2);
    const OrderedMap<QString, int> &constOm = om;

    // The algorithms see the values, in insertion order
    QCOMPARE(int(std::distance(om.begin(), om.end())), 4);
    QCOMPARE(int(std::distance(constOm.begin(), constOm.end())), 4);
    QCOMPARE(std::accumulate(constOm.begin(), constOm.end(), 0), 10);
    QCOMPARE(int(std::count_if(constOm.begin(), constOm.end(), isEven)), 2);
    QVERIFY(std::any_of(constOm.begin(), constOm.end(), isEven));
    QVERIFY(!std::all_of(constOm.begin(), constOm.end(), isEven));

    OrderedMap<QString, int>::const_iterator found = std::find(constOm.begin(), constOm.end(), 4);
    QVERIFY(found != constOm.end());
    QCOMPARE(found.key(), QString("d"));
    QVERIFY(std::find(constOm.begin(), constOm.end(), 5) == constOm.end());

    OrderedMap<QString, int>::iterator firstEven = std::find_if(om.begin(), om.end(), isEven);
    QCOMPARE(firstEven.key(), QString("d"));
    QCOMPARE(std::next(firstEven).key(), QString("b"));
    QCOMPARE(std::prev(firstEven).key(), QString("a"));

    // Algorithms can write values through the non-const iterator
    std::replace(om.begin(), om.end(), 4, 40);
    QCOMPARE(om.value(QString("d")), 40);
    QCOMPARE(om.keys(), QList<QString>() << "c" << "a" << "d" << "b");

    // Walk from the newest entry to the oldest
    typedef std::reverse_iterator<OrderedMap<QString, int>::const_iterator> ReverseIterator;
    QList<int> reversed;
    for (ReverseIterator rit(constOm.end()); rit != ReverseIterator(constOm.begin()); ++rit) {
        reversed.append(*rit);
    }
    QCOMPARE(reversed, QList<int>() << 2 << 40 << 1 << 3);
}

void TestOrderedMap::noexceptMoveTest()
{
    typedef OrderedMap<int, QString> Map;

    QVERIFY(std::is_nothrow_move_constructible<Map>::value);
    QVERIFY(std::is_nothrow_move_assignable<Map>::value);

    // A growing std::vector moves its maps only if the move cannot throw.
    // A moved map keeps its list nodes, so this iterator stays valid.
    std::vector<Map> maps(1);
    maps[0].insert(1, QString("one"));
    Map::iterator it = maps[0].begin();

    for (int i = 0; i < 100; i++) {
        maps.push_back(Map());
    }

    QCOMPARE(it.value(), QString("one"));
    QVERIFY(it == maps[0].begin());
}

void TestOrderedMap::movedFromMapIsEmptyTest()
{
    OrderedMap<int, QString> source;
    source.insert(1, QString("one"));

    OrderedMap<int, QString> target(std::move(source));

    QVERIFY(source.isEmpty());
    QVERIFY(!source.contains(1));
    QVERIFY(source.begin() == source.end());
    QCOMPARE(int(target.size()), 1);

    // The moved-from map must stay usable
    source.insert(2, QString("two"));
    QCOMPARE(source.keys(), QList<int>() << 2);
    QCOMPARE(target.keys(), QList<int>() << 1);
}

static OrderedMap<int, int> makeEmptyMap()
{
    return {};
}

void TestOrderedMap::emptyBracesTest()
{
    OrderedMap<int, int> om = {};
    QVERIFY(om.isEmpty());
    QVERIFY(makeEmptyMap().isEmpty());

    om.insert(1, 1);
    om = {};
    QVERIFY(om.isEmpty());
}

void TestOrderedMap::mixedIteratorComparisonTest()
{
    OrderedMap<int, int> om;
    om.insert(1, 1);
    om.insert(2, 2);
    const OrderedMap<int, int> &constOm = om;

    OrderedMap<int, int>::iterator it = om.begin();
    OrderedMap<int, int>::const_iterator cit = constOm.begin();

    QVERIFY(it == cit);
    QVERIFY(cit == it);
    QVERIFY(!(it != cit));
    QVERIFY(!(cit != it));

    ++cit;
    QVERIFY(it != cit);
    QVERIFY(cit != it);
    QVERIFY(!(it == cit));
    QVERIFY(!(cit == it));

    QVERIFY(om.find(2) != constOm.end());
    QVERIFY(om.end() == constOm.find(3));
}

void TestOrderedMap::reverseIterationTest()
{
    OrderedMap<QString, int> om;
    om.insert(QString("c"), 3);
    om.insert(QString("a"), 1);
    om.insert(QString("b"), 2);
    const OrderedMap<QString, int> &constOm = om;

    QList<int> values;
    for (OrderedMap<QString, int>::const_reverse_iterator rit = constOm.rbegin(); rit != constOm.rend(); ++rit) {
        values.append(*rit);
    }
    QCOMPARE(values, QList<int>() << 2 << 1 << 3);

    // base() is one step after the entry the reverse iterator refers to
    QList<QString> keys;
    for (OrderedMap<QString, int>::reverse_iterator rit = om.rbegin(); rit != om.rend(); ++rit) {
        keys.append(std::prev(rit.base()).key());
        *rit *= 10;
    }
    QCOMPARE(keys, QList<QString>() << "b" << "a" << "c");
    QCOMPARE(om.values(), QList<int>() << 30 << 10 << 20);

    OrderedMap<QString, int> empty;
    QVERIFY(empty.rbegin() == empty.rend());
}

void TestOrderedMap::eraseConstIteratorTest()
{
    OrderedMap<int, int> om;
    om.insert(3,3);
    om.insert(2,2);
    om.insert(1,1);
    const OrderedMap<int, int> &constOm = om;

    OrderedMap<int, int>::const_iterator cit = constOm.find(2);
    OrderedMap<int, int>::iterator next = om.erase(cit);

    QVERIFY(!om.contains(2));
    QCOMPARE(next.key(), 1);
    QCOMPARE(om.keys(), QList<int>() << 3 << 1);

    QVERIFY(om.erase(constOm.end()) == om.end());
    QCOMPARE(int(om.size()), 2);
}

QTEST_MAIN(TestOrderedMap)

#include "testorderedmap.moc"
