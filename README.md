# Qt Ordered Map

[![Qt 5.12+ and Qt 6](https://img.shields.io/badge/Qt-5.12%2B%20%7C%206-41CD52?logo=qt&logoColor=white)](#requirements)
[![Github Issues](https://img.shields.io/github/issues/mandeepsandhu/qt-ordered-map.svg)](https://github.com/mandeepsandhu/qt-ordered-map/issues)
[![Tests](https://github.com/mandeepsandhu/qt-ordered-map/actions/workflows/tests.yml/badge.svg?branch=master)](https://github.com/mandeepsandhu/qt-ordered-map/actions/workflows/tests.yml)
[![Average time to resolve an issue](http://isitmaintained.com/badge/resolution/mandeepsandhu/qt-ordered-map.svg)](http://isitmaintained.com/project/mandeepsandhu/qt-ordered-map
"Average time to resolve an issue")

A **Qt** based implementation of an *ordered map*. It works with **Qt 5** (5.12 or newer) and **Qt 6**, and is a single header file.

An ordered map stores key-value pairs according to the *insertion order* of the keys. It supports a sub-set of the **QMap** API, as certain APIs like <code>QMap::insertMulti()</code> etc do not make sense for an ordered map.

<code>OrderedMap</code> stores keys according to their insertion order, so if you add a key that already exists, it's order is changed to being the last key in the map. Eg:

```C++
#include "orderedmap.h"
...
OrderedMap<int, int> om;
om.insert(1,1);
om.insert(2,2);
// Order of keys is [1, 2]

om.insert(1,1);
// Order of keys is [2, 1]
```

Here, another example that shows a map of `QString` > `int`:

```C++
OrderedMap<QString, int> map;

// put some values
map["z-key"] = 10;
map["a-key"] = 20;
map["c-key"] = 15;

// edit some values
map["a-key"] = 21;

for (int value : map.values()) {
    qDebug() << value;
}

// [Output will be]:
// > 10
// > 21
// > 15

for (const QString &key : map.keys()) {
    qDebug() << key << ">" << map[key];
}

// [Output will be]:
// > "z-key" > 10
// > "a-key" > 21
// > "c-key" > 15
```

Iterators
=========
<code>OrderedMap::iterator</code> and <code>OrderedMap::const_iterator</code> are standard bidirectional iterators, so the map works with the algorithms of the C++ standard library. Like the iterators of <code>QMap</code> and <code>QHash</code>, they point to the **value**. Use <code>it.key()</code> to get the key.

```C++
OrderedMap<QString, int> map;
map["z-key"] = 10;
map["a-key"] = 20;

auto it = std::find(map.begin(), map.end(), 20);   // searches the values
qDebug() << it.key();                              // "a-key"

int total = std::accumulate(map.begin(), map.end(), 0);   // 30
```

<code>rbegin()</code> and <code>rend()</code> walk the map from the newest entry to the oldest. A reverse iterator gives the value. To get the key, step back from <code>base()</code>:

```C++
for (auto rit = map.rbegin(); rit != map.rend(); ++rit) {
    qDebug() << std::prev(rit.base()).key() << *rit;
}

// [Output will be]:
// > "a-key" 20
// > "z-key" 10
```

Requirements
============
- Qt 5.12 or newer, or Qt 6. The tests run in CI on Qt 5.12, 5.15, 6.2 and 6.4.
- A compiler with C++11 support. Qt 4 is no longer supported.
- The key type for the <code>OrderedMap</code> **must** provide <code>operator==()</code> and a global hash function called <code>qHash()</code>.

Limitations
===========
- Do not use <code>foreach</code> / <code>Q_FOREACH</code> over an <code>OrderedMap</code>. It copies the whole map first, and Qt 6 warns about it. Use a range-based <code>for</code> loop.

Copy behaviour
==============
<code>OrderedMap</code> does **not** use implicit sharing (copy-on-write). This is different from Qt containers like <code>QMap</code>, <code>QHash</code> and <code>QList</code>, and it is a design decision.

- Every copy is a deep copy. The copy constructor and the copy assignment operator copy all entries, which takes **O(n)** time.
- A copy is fully independent. A change to one map never affects the other.
- Moving is cheap. The move constructor and the move assignment operator take **O(1)** time and are <code>noexcept</code>, so a <code>std::vector</code> of maps moves them when it grows.

To avoid copies you do not need:

```C++
// Pass and return by const reference
void print(const OrderedMap<QString, int> &map);
const OrderedMap<QString, int> &items() const { return m_items; }

// Move a map you no longer need
m_items = std::move(newItems);
```

In return, iterators and references are stable. An iterator, or a reference to a value, stays valid until its own entry is removed. It stays valid when you:

- insert or remove other keys
- insert the same key again (the entry moves to the end of the order)
- move the map to another <code>OrderedMap</code>; the iterator then refers to the entry in the new map

They become invalid when you remove that entry, call <code>clear()</code>, assign another map to the map by copy, or destroy the map. An <code>end()</code> iterator does not stay valid when the map is moved.

Performance
===========
<code>OrderedMap</code> stores the key-value pairs in a linked list (<code>std::list</code>), in insertion order. A hashtable (<code>QHash</code>) maps each key to its list node for lookup by key. Iterating over the map walks the list and needs no hash lookups.

<table border=2 cellspacing="2" cellpadding="5%">
<tr>
    <th rowspan=2></th>
    <th colspan=2>Key Lookup</th>
    <th colspan=2>Insertion</th>
    <th colspan=2>Removal</th>
</tr>
<tr>
    <th>Average</th>
    <th>Worst Case</th>
    <th>Average</th>
    <th>Worst Case</th>
    <th>Average</th>
    <th>Worst Case</th>
</tr>
<tr>
    <td align="center">OrderedMap</td>
    <td align="center">Amortized <b>O(1)<b></td>
    <td align="center"><b>O(n)</b></td>
    <td align="center">Amortized <b>O(1)</b></td>
    <td align="center"><b>O(n)</b></td>
    <td align="center">Amortized <b>O(1)</b></td>
    <td align="center"><b>O(n)</b></td>
</tr>
</table>

Benchmark
---------
<code>tests/performance</code> has a QtTest benchmark that times <code>OrderedMap</code> next to <code>QHash</code> and <code>QMap</code>:

```sh
mkdir build-bench && cd build-bench
qmake ../tests/performance/performance.pro
make
./bench_orderedmap                      # all benchmarks
./bench_orderedmap iterate_OrderedMap   # only one
```

CI builds and runs the benchmark and prints the timings in the job log. It does not fail on slow timings.

