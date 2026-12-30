#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <vector>
#include <list>
#include <string>
#include <stdexcept>
#include <utility>

using namespace std;

class DiscussionException : public runtime_error {
public:
    explicit DiscussionException(const string& msg) : runtime_error(msg) {}
};

template <typename V>
class HashTable {
private:
    static const size_t TABLE_SIZE = 101;
    vector<list<pair<string, V>>> table;

    size_t computeHash(const string& str) const {
        unsigned long long h = 0;
        for (char c : str) {
            h = h * 31 + static_cast<unsigned char>(c);
        }
        return static_cast<size_t>(h % TABLE_SIZE);
    }

public:
    HashTable() : table(TABLE_SIZE) {}

    void insert(const string& key, const V& value) {
        size_t idx = computeHash(key);
        for (auto& kv : table[idx]) {
            if (kv.first == key) {
                kv.second = value;
                return;
            }
        }
        table[idx].emplace_back(key, value);
    }

    V* find(const string& key) {
        size_t idx = computeHash(key);
        for (auto& kv : table[idx]) {
            if (kv.first == key) return &kv.second;
        }
        return nullptr;
    }

    bool remove(const string& key) {
        size_t idx = computeHash(key);
        auto& bucket = table[idx];
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->first == key) {
                bucket.erase(it);
                return true;
            }
        }
        return false;
    }

    void clear() {
        for (auto& bucket : table) bucket.clear();
    }
};

#endif