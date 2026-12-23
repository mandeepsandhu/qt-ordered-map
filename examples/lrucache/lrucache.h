#ifndef LRUCACHE_H
#define LRUCACHE_H

#include "orderedmap.h"

template <typename Key, typename T>
class LruCache
{
public:
    LruCache() : cap_(0) {}
    explicit LruCache(int capacity) : cap_(capacity) {}

    int capacity() const {
        return cap_;
    }

    void setCapacity(int capacity) {
        cap_ = capacity;
        while (entries.size() > cap_) {
            entries.erase(entries.begin());
        }
    }

    void clear() {
        entries.clear();
    }

    typename OrderedMap<Key, T>::size_type size() const {
        return entries.size();
    }

    bool contains(const Key &key) const {
        return entries.contains(key);
    }

    void insert(const Key &key, const T &value) {
        entries.insert(key, value);

        if (entries.size() > cap_) {
            entries.erase(entries.begin());
        }
    }

    T value(const Key &key) {
        typename OrderedMap<Key, T>::iterator it = entries.find(key);
        if (it == entries.end()) {
            return T();
        }
        T value = it.value();
        // Inserting an existing key moves its entry to the end, which marks it as most recently used
        entries.insert(key, value);
        return value;
    }

    void remove(const Key &key) {
        entries.remove(key);
    }

    QList<Key> keys() const {
        return entries.keys();
    }

private:
    int cap_;
    OrderedMap<Key, T> entries;
};

#endif // LRUCACHE_H
