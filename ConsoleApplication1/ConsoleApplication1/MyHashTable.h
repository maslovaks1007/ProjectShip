#ifndef MYHASHTABLE_H
#define MYHASHTABLE_H

#include <vector>
#include <list>
#include <string>
#include <utility>
#include <stdexcept>
#include <functional>

using namespace std;

// Собственная хэш-таблица с методом цепочек
template<typename K, typename V>
class MyHashTable {
private:
    struct Entry {
        K key;
        V value;
        Entry(const K& k, const V& v) : key(k), value(v) {}
    };

    vector<list<Entry>> buckets;
    size_t num_elements;
    int collisions;

    // Исправленная хэш-функция
    size_t hash(const K& key) const {
        // Используем стандартный хэш для ключа
        std::hash<K> hasher;
        return hasher(key) % buckets.size();
    }

public:
    MyHashTable(size_t size = 101) : buckets(size), num_elements(0), collisions(0) {}

    void insert(const K& key, const V& value) {
        size_t index = hash(key);
        auto& bucket = buckets[index];

        for (auto& entry : bucket) {
            if (entry.key == key) {
                entry.value = value;
                return;
            }
        }

        bucket.push_back(Entry(key, value));
        num_elements++;

        if (bucket.size() > 1) {
            collisions++;
        }
    }

    bool find(const K& key, V& value) const {
        size_t index = hash(key);
        const auto& bucket = buckets[index];

        for (const auto& entry : bucket) {
            if (entry.key == key) {
                value = entry.value;
                return true;
            }
        }
        return false;
    }

    bool remove(const K& key) {
        size_t index = hash(key);
        auto& bucket = buckets[index];

        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->key == key) {
                bucket.erase(it);
                num_elements--;
                return true;
            }
        }
        return false;
    }

    int get_collisions() const {
        return collisions;
    }

    size_t size() const {
        return num_elements;
    }

    double load_factor() const {
        return static_cast<double>(num_elements) / buckets.size();
    }

    void clear() {
        for (auto& bucket : buckets) {
            bucket.clear();
        }
        num_elements = 0;
        collisions = 0;
    }

    size_t bucket_count() const {
        return buckets.size();
    }
};

#endif // MYHASHTABLE_H