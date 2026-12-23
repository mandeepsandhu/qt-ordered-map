#ifndef ORDEREDMAP_H
#define ORDEREDMAP_H
/***************************************************************************
 *                                                                         *
 *   Copyright (C) 2013, 2017-2019 by Mandeep Sandhu                       *
 *                                         - <mandeepsandhu.chd@gmail.com> *
 *   Copyright (C) 2022 by Vadim Peretokin - <vperetokin@gmail.com>        *
 *   Copyright (C) 2022 by Stephen Lyons - <slysven@virginmedia.com>       *
 *                                                                         *
 *   All rights reserved.                                                  *
 *                                                                         *
 *   Redistribution and use in source and binary forms, with or without    *
 *   modification, are permitted provided that the following conditions    *
 *   are met:                                                              *
 *                                                                         *
 *     Redistributions of source code must retain the above copyright      *
 *     notice, this list of conditions and the following disclaimer.       *
 *                                                                         *
 *     Redistributions in binary form must reproduce the above copyright   *
 *     notice, this list of conditions and the following disclaimer in     *
 *     the documentation and/or other materials provided with the          *
 *     distribution.                                                       *
 *                                                                         *
 *   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS   *
 *   "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT     *
 *   LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS     *
 *   FOR A PARTICULAR PURPOSE ARE  DISCLAIMED. IN NO EVENT SHALL THE       *
 *   COPYRIGHT *HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, *
 *   INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,  *
 *   BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;      *
 *   LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER      *
 *   CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT    *
 *   LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN     *
 *   ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE       *
 *   POSSIBILITY OF SUCH DAMAGE.                                           *
 *                                                                         *
 ***************************************************************************
 *                    BSD 2-Clause "Simplified" Licence                    *
 ***************************************************************************/

#include <QtGlobal>
#include <QHash>
#include <QList>

#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <list>
#include <utility>

/* Entries (key and value) live in a linked list, in insertion order.
 * A hash maps each key to its list node, for lookup by key.
 */
template <typename Key, typename Value>
class OrderedMap
{
    typedef std::pair<Key, Value> Entry;
    typedef std::list<Entry> EntryList;
    typedef typename EntryList::iterator EntryIterator;
    typedef typename EntryList::const_iterator EntryConstIterator;
    typedef QHash<Key, EntryIterator> Index;
    typedef typename Index::iterator IndexIterator;
    typedef typename Index::const_iterator IndexConstIterator;

public:

    class iterator;
    class const_iterator;

    typedef typename OrderedMap<Key, Value>::iterator Iterator;
    typedef typename OrderedMap<Key, Value>::const_iterator ConstIterator;

    // operator* gives the value. For the key use std::prev(rit.base()).key()
    typedef std::reverse_iterator<iterator> reverse_iterator;
    typedef std::reverse_iterator<const_iterator> const_reverse_iterator;

    typedef Key key_type;
    typedef Value mapped_type;

    // Same size type as the Qt containers: int in Qt 5, qsizetype in Qt 6
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    typedef qsizetype size_type;
#else
    typedef int size_type;
#endif

    OrderedMap();

    OrderedMap(std::initializer_list<std::pair<Key,Value> > list);

    OrderedMap(const OrderedMap<Key, Value>& other);

    OrderedMap(OrderedMap<Key, Value>&& other) noexcept;

    void clear();

    bool contains(const Key &key) const;

    size_type count() const;

    bool empty() const;

    iterator insert(const Key &key, const Value &value);

    bool isEmpty() const;

    QList<Key> keys() const;

    int remove(const Key &key);

    size_type size() const;

    Value take(const Key &key);

    Value value(const Key &key) const;

    Value value(const Key &key, const Value &defaultValue) const;

    QList<Value> values() const;

    OrderedMap<Key, Value> & operator=(const OrderedMap<Key, Value>& other);

    OrderedMap<Key, Value> & operator=(OrderedMap<Key, Value>&& other) noexcept;

    bool operator==(const OrderedMap<Key, Value> &other) const;

    bool operator!=(const OrderedMap<Key, Value> &other) const;

    Value& operator[](const Key &key);

    const Value operator[](const Key &key) const;

    iterator begin();

    const_iterator begin() const;

    iterator end();

    const_iterator end() const;

    reverse_iterator rbegin();

    const_reverse_iterator rbegin() const;

    reverse_iterator rend();

    const_reverse_iterator rend() const;

    iterator erase(iterator pos);

    iterator erase(const_iterator pos);

    iterator find(const Key& key);

    const_iterator find(const Key& key) const;

    class iterator
    {
        EntryIterator entryIter;
        friend class const_iterator;
        friend class OrderedMap;

    public:
        // Read by std::iterator_traits, so standard algorithms accept the iterator
        typedef std::bidirectional_iterator_tag iterator_category;
        typedef Value value_type;
        typedef std::ptrdiff_t difference_type;
        typedef Value *pointer;
        typedef Value &reference;

        iterator() {}

        explicit iterator(const EntryIterator &entryIter) :
            entryIter(entryIter) {}

        const Key & key() const
        {
            return entryIter->first;
        }

        Value & value() const
        {
            return entryIter->second;
        }

        Value & operator*() const
        {
            return value();
        }

        Value * operator->() const
        {
            return &value();
        }

        iterator operator+(int i) const
        {
            EntryIterator e = entryIter;
            std::advance(e, i);

            return iterator(e);
        }

        iterator operator-(int i) const
        {
            return operator +(- i);
        }

        iterator& operator+=(int i)
        {
            std::advance(entryIter, i);
            return *this;
        }

        iterator& operator-=(int i)
        {
            std::advance(entryIter, -i);
            return *this;
        }

        iterator& operator++()
        {
            ++entryIter;
            return *this;
        }

        iterator operator++(int)
        {
            iterator it = *this;
            entryIter++;
            return it;
        }

        iterator& operator--()
        {
            --entryIter;
            return *this;
        }

        iterator operator--(int)
        {
            iterator it = *this;
            entryIter--;
            return it;
        }

        bool operator ==(const iterator &other) const
        {
            return (entryIter == other.entryIter);
        }

        bool operator !=(const iterator &other) const
        {
            return (entryIter != other.entryIter);
        }

        bool operator ==(const const_iterator &other) const
        {
            return (const_iterator(*this) == other);
        }

        bool operator !=(const const_iterator &other) const
        {
            return (const_iterator(*this) != other);
        }
    };

    class const_iterator
    {

        EntryConstIterator entryIter;
        friend class OrderedMap;

    public:
        typedef std::bidirectional_iterator_tag iterator_category;
        typedef Value value_type;
        typedef std::ptrdiff_t difference_type;
        typedef const Value *pointer;
        typedef const Value &reference;

        const_iterator() {}

        const_iterator(const iterator &i) :
            entryIter(i.entryIter) {}

        explicit const_iterator(const EntryConstIterator &entryIter) :
            entryIter(entryIter) {}

        const Key & key() const
        {
            return entryIter->first;
        }

        const Value & value() const
        {
            return entryIter->second;
        }

        const Value & operator*() const
        {
            return value();
        }

        const Value * operator->() const
        {
            return &value();
        }

        const_iterator operator+(int i) const
        {
            EntryConstIterator e = entryIter;
            std::advance(e, i);

            return const_iterator(e);
        }

        const_iterator operator-(int i) const
        {
            return operator +(- i);
        }

        const_iterator& operator+=(int i)
        {
            std::advance(entryIter, i);
            return *this;
        }

        const_iterator& operator-=(int i)
        {
            std::advance(entryIter, -i);
            return *this;
        }

        const_iterator& operator++()
        {
            ++entryIter;
            return *this;
        }

        const_iterator operator++(int)
        {
            const_iterator it = *this;
            entryIter++;
            return it;
        }

        const_iterator& operator--()
        {
            --entryIter;
            return *this;
        }

        const_iterator operator--(int)
        {
            const_iterator it = *this;
            entryIter--;
            return it;
        }

        bool operator ==(const const_iterator &other) const
        {
            return (entryIter == other.entryIter);
        }

        bool operator !=(const const_iterator &other) const
        {
            return (entryIter != other.entryIter);
        }
    };

private:
    void rebuildIndex();

    EntryList entries;
    Index index;
};

template <typename Key, typename Value>
OrderedMap<Key, Value>::OrderedMap() {}

template<typename Key, typename Value>
OrderedMap<Key, Value>::OrderedMap(std::initializer_list<std::pair<Key, Value> > list)
{
    typedef typename std::initializer_list<std::pair<Key,Value> >::const_iterator const_initlist_iter;
    for (const_initlist_iter it = list.begin(); it != list.end(); ++it)
        insert(it->first, it->second);
}


template <typename Key, typename Value>
OrderedMap<Key, Value>::OrderedMap(const OrderedMap<Key, Value>& other) :
    entries(other.entries)
{
    rebuildIndex();
}

// Moving a std::list keeps iterators to its nodes valid, so the index stays correct
template <typename Key, typename Value>
OrderedMap<Key, Value>::OrderedMap(OrderedMap<Key, Value>&& other) noexcept :
    entries(std::move(other.entries)),
    index(std::move(other.index))
{
}

template <typename Key, typename Value>
void OrderedMap<Key, Value>::clear()
{
    index.clear();
    entries.clear();
}

template <typename Key, typename Value>
bool OrderedMap<Key, Value>::contains(const Key &key) const
{
    return index.contains(key);
}

template <typename Key, typename Value>
typename OrderedMap<Key, Value>::size_type OrderedMap<Key, Value>::count() const
{
    return index.count();
}

template <typename Key, typename Value>
bool OrderedMap<Key, Value>::empty() const
{
    return index.empty();
}

template <typename Key, typename Value>
typename OrderedMap<Key, Value>::iterator OrderedMap<Key, Value>::insert(const Key &key, const Value &value)
{
    IndexIterator it = index.find(key);

    if (it == index.end()) {
        EntryIterator entryIter = entries.insert(entries.end(), Entry(key, value));
        index.insert(key, entryIter);
        return iterator(entryIter);
    }

    // Existing key: update the value and move its node to the end
    EntryIterator entryIter = it.value();
    entryIter->second = value;
    entries.splice(entries.end(), entries, entryIter);
    return iterator(entryIter);
}

template <typename Key, typename Value>
bool OrderedMap<Key, Value>::isEmpty() const
{
    return index.isEmpty();
}

template<typename Key, typename Value>
QList<Key> OrderedMap<Key, Value>::keys() const
{
    QList<Key> keys;
    keys.reserve(index.size());
    for (EntryConstIterator it = entries.begin(); it != entries.end(); ++it) {
        keys.append(it->first);
    }
    return keys;
}

template<typename Key, typename Value>
int OrderedMap<Key, Value>::remove(const Key &key)
{
    IndexIterator it = index.find(key);
    if (it == index.end()) {
        return 0;
    }
    entries.erase(it.value());
    index.erase(it);
    return 1;
}

template<typename Key, typename Value>
typename OrderedMap<Key, Value>::size_type OrderedMap<Key, Value>::size() const
{
    return index.size();
}

template<typename Key, typename Value>
void OrderedMap<Key, Value>::rebuildIndex()
{
    index.clear();
    index.reserve(size_type(entries.size()));
    for (EntryIterator it = entries.begin(); it != entries.end(); ++it) {
        index.insert(it->first, it);
    }
}

template<typename Key, typename Value>
Value OrderedMap<Key, Value>::take(const Key &key)
{
    IndexIterator it = index.find(key);
    if (it == index.end()) {
        return Value();
    }
    Value value = it.value()->second;
    entries.erase(it.value());
    index.erase(it);
    return value;
}

template <typename Key, typename Value>
Value OrderedMap<Key, Value>::value(const Key &key) const
{
    IndexConstIterator it = index.constFind(key);
    if (it == index.constEnd()) {
        return Value();
    }
    return it.value()->second;
}

template <typename Key, typename Value>
Value OrderedMap<Key, Value>::value(const Key &key, const Value &defaultValue) const
{
    IndexConstIterator it = index.constFind(key);
    if (it == index.constEnd()) {
        return defaultValue;
    }
    return it.value()->second;
}

template <typename Key, typename Value>
QList<Value> OrderedMap<Key, Value>::values() const
{
    QList<Value> values;
    values.reserve(index.size());
    for (EntryConstIterator it = entries.begin(); it != entries.end(); ++it) {
        values.append(it->second);
    }
    return values;
}

template <typename Key, typename Value>
OrderedMap<Key, Value> & OrderedMap<Key, Value>::operator=(const OrderedMap<Key, Value>& other)
{
    if (this != &other) {
        entries = other.entries;
        rebuildIndex();
    }
    return *this;
}

template <typename Key, typename Value>
OrderedMap<Key, Value> & OrderedMap<Key, Value>::operator=(OrderedMap<Key, Value>&& other) noexcept
{
    if (this != &other) {
        // swap keeps the iterators stored in index paired with their list
        entries.swap(other.entries);
        index.swap(other.index);
    }
    return *this;
}

template <typename Key, typename Value>
bool OrderedMap<Key, Value>::operator==(const OrderedMap<Key, Value> &other) const
{
    // 2 Ordered maps are equal if they have the same contents in the same order
    return (index.size() == other.index.size()) && (entries == other.entries);
}

template <typename Key, typename Value>
bool OrderedMap<Key, Value>::operator!=(const OrderedMap<Key, Value> &other) const
{
    return !(*this == other);
}

template <typename Key, typename Value>
Value& OrderedMap<Key, Value>::operator[](const Key &key)
{
    IndexIterator it = index.find(key);
    if (it != index.end()) {
        return it.value()->second;
    }
    EntryIterator entryIter = entries.insert(entries.end(), Entry(key, Value()));
    index.insert(key, entryIter);
    return entryIter->second;
}

template <typename Key, typename Value>
const Value OrderedMap<Key, Value>::operator[](const Key &key) const
{
    return value(key);
}

template <typename Key, typename Value>
typename OrderedMap<Key, Value>::iterator OrderedMap<Key, Value>::begin()
{
    return iterator(entries.begin());
}

template <typename Key, typename Value>
typename OrderedMap<Key, Value>::const_iterator OrderedMap<Key, Value>::begin() const
{
    return const_iterator(entries.begin());
}


template <typename Key, typename Value>
typename OrderedMap<Key, Value>::iterator OrderedMap<Key, Value>::end()
{
    return iterator(entries.end());
}

template <typename Key, typename Value>
typename OrderedMap<Key, Value>::const_iterator OrderedMap<Key, Value>::end() const
{
    return const_iterator(entries.end());
}

template <typename Key, typename Value>
typename OrderedMap<Key, Value>::reverse_iterator OrderedMap<Key, Value>::rbegin()
{
    return reverse_iterator(end());
}

template <typename Key, typename Value>
typename OrderedMap<Key, Value>::const_reverse_iterator OrderedMap<Key, Value>::rbegin() const
{
    return const_reverse_iterator(end());
}

template <typename Key, typename Value>
typename OrderedMap<Key, Value>::reverse_iterator OrderedMap<Key, Value>::rend()
{
    return reverse_iterator(begin());
}

template <typename Key, typename Value>
typename OrderedMap<Key, Value>::const_reverse_iterator OrderedMap<Key, Value>::rend() const
{
    return const_reverse_iterator(begin());
}

template <typename Key, typename Value>
typename OrderedMap<Key, Value>::iterator OrderedMap<Key, Value>::erase(iterator pos)
{
    return erase(const_iterator(pos));
}

template <typename Key, typename Value>
typename OrderedMap<Key, Value>::iterator OrderedMap<Key, Value>::erase(const_iterator pos)
{
    if (pos.entryIter == entries.end()) {
        return end();
    }
    index.remove(pos.entryIter->first);
    return iterator(entries.erase(pos.entryIter));
}

template <typename Key, typename Value>
typename OrderedMap<Key, Value>::iterator OrderedMap<Key, Value>::find(const Key& key)
{
    IndexIterator it = index.find(key);
    if (it == index.end()) {
        return end();
    }

    return iterator(it.value());
}

template <typename Key, typename Value>
typename OrderedMap<Key, Value>::const_iterator OrderedMap<Key, Value>::find(const Key& key) const
{
    IndexConstIterator it = index.constFind(key);
    if (it == index.constEnd()) {
        return end();
    }

    return const_iterator(EntryConstIterator(it.value()));
}

#endif // ORDEREDMAP_H
