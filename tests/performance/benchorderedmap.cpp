#include <QtTest/QtTest>
#include <QHash>
#include <QMap>
#include <QString>
#include <QVector>

#include "orderedmap.h"

/* Each benchmark runs for OrderedMap, and for QHash and QMap as a reference.
 * Run one benchmark with: ./bench_orderedmap iterate_OrderedMap
 */
class BenchOrderedMap : public QObject
{
    Q_OBJECT

    typedef OrderedMap<QString, QString> OMap;
    typedef QHash<QString, QString> Hash;
    typedef QMap<QString, QString> Map;

private Q_SLOTS:
    void initTestCase();

    void insertNew_OrderedMap() { insertNew<OMap>(); }
    void insertNew_QHash() { insertNew<Hash>(); }
    void insertNew_QMap() { insertNew<Map>(); }

    void insertExisting_OrderedMap() { insertExisting<OMap>(); }
    void insertExisting_QHash() { insertExisting<Hash>(); }
    void insertExisting_QMap() { insertExisting<Map>(); }

    void lookup_OrderedMap() { lookup<OMap>(); }
    void lookup_QHash() { lookup<Hash>(); }
    void lookup_QMap() { lookup<Map>(); }

    void iterate_OrderedMap() { iterate<OMap>(); }
    void iterate_QHash() { iterate<Hash>(); }
    void iterate_QMap() { iterate<Map>(); }

    void insertThenRemove_OrderedMap() { insertThenRemove<OMap>(); }
    void insertThenRemove_QHash() { insertThenRemove<Hash>(); }
    void insertThenRemove_QMap() { insertThenRemove<Map>(); }

    // QHash and QMap are implicitly shared, so these have no fair reference
    void values_OrderedMap();
    void copy_OrderedMap();
    void equality_OrderedMap();

private:
    enum { ItemCount = 100000 };

    template <typename Container> Container filled() const;

    template <typename Container> void insertNew();
    template <typename Container> void insertExisting();
    template <typename Container> void lookup();
    template <typename Container> void iterate();
    template <typename Container> void insertThenRemove();

    QVector<QString> keys;
    // Keys in a scattered order, so lookups do not follow insertion order
    QVector<QString> lookupKeys;
    // Results are added here so the compiler cannot drop the measured work
    qint64 sink;
};

void BenchOrderedMap::initTestCase()
{
    sink = 0;
    keys.reserve(ItemCount);
    lookupKeys.reserve(ItemCount);
    for (int i = 0; i < ItemCount; i++) {
        keys.append(QString("key-%1").arg(i));
    }
    for (int i = 0; i < ItemCount; i++) {
        // 7919 is prime and does not divide ItemCount, so every key is used once
        lookupKeys.append(keys.at(int((i * Q_INT64_C(7919)) % ItemCount)));
    }
}

template <typename Container>
Container BenchOrderedMap::filled() const
{
    Container container;
    for (int i = 0; i < ItemCount; i++) {
        container.insert(keys.at(i), keys.at(i));
    }
    return container;
}

template <typename Container>
void BenchOrderedMap::insertNew()
{
    QBENCHMARK {
        Container container;
        for (int i = 0; i < ItemCount; i++) {
            container.insert(keys.at(i), keys.at(i));
        }
        sink += container.size();
    }
}

template <typename Container>
void BenchOrderedMap::insertExisting()
{
    Container container = filled<Container>();
    QBENCHMARK {
        for (int i = 0; i < ItemCount; i++) {
            container.insert(keys.at(i), keys.at(i));
        }
    }
    QCOMPARE(int(container.size()), int(ItemCount));
}

template <typename Container>
void BenchOrderedMap::lookup()
{
    const Container container = filled<Container>();
    QBENCHMARK {
        for (int i = 0; i < ItemCount; i++) {
            sink += container.value(lookupKeys.at(i)).size();
        }
    }
    QVERIFY(sink > 0);
}

template <typename Container>
void BenchOrderedMap::iterate()
{
    const Container container = filled<Container>();
    QBENCHMARK {
        typename Container::const_iterator it = container.begin();
        for (; it != container.end(); ++it) {
            sink += it.value().size();
        }
    }
    QVERIFY(sink > 0);
}

template <typename Container>
void BenchOrderedMap::insertThenRemove()
{
    QBENCHMARK {
        Container container = filled<Container>();
        for (int i = 0; i < ItemCount; i++) {
            container.remove(keys.at(i));
        }
        sink += container.size();
    }
}

void BenchOrderedMap::values_OrderedMap()
{
    const OMap om = filled<OMap>();
    QBENCHMARK {
        sink += om.values().size();
    }
    QVERIFY(sink > 0);
}

void BenchOrderedMap::copy_OrderedMap()
{
    const OMap om = filled<OMap>();
    QBENCHMARK {
        OMap copy(om);
        sink += copy.size();
    }
    QVERIFY(sink > 0);
}

void BenchOrderedMap::equality_OrderedMap()
{
    const OMap om = filled<OMap>();
    const OMap copy(om);
    bool equal = false;
    QBENCHMARK {
        equal = (om == copy);
    }
    QVERIFY(equal);
}

QTEST_APPLESS_MAIN(BenchOrderedMap)

#include "benchorderedmap.moc"
