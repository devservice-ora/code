#ifndef ARRAY_LIST_TYPE_H
#define ARRAY_LIST_TYPE_H

#include <iostream>
#include <functional>
#include <stdexcept>
#include <utility>

using namespace std;

template <typename T>
class ArrayListType {
protected:
    T* list;
    int length;
    int maxSize;

public:
    explicit ArrayListType(int size = 100) : length(0), maxSize(size) {
        if (size <= 0) maxSize = 100;
        list = new T[maxSize];
    }

    virtual ~ArrayListType() {
        delete[] list;
    }

    bool isEmpty() const { return length == 0; }
    bool isFull() const { return length == maxSize; }
    int listSize() const { return length; }
    int maxListSize() const { return maxSize; }

    void print() const {
        for (int i = 0; i < length; ++i)
            cout << list[i] << "\n";
    }

    bool isItemAtEqual(int location, const T& item) const {
        if (location < 0 || location >= length) return false;
        return list[location] == item;
    }

    void insertAt(int location, const T& item) {
        if (isFull() || location < 0 || location > length) {
            throw out_of_range("Cannot insert at specified location.");
        }
        for (int i = length; i > location; --i) {
            list[i] = list[i - 1];
        }
        list[location] = item;
        ++length;
    }

    void insertEnd(const T& item) {
        if (isFull()) throw overflow_error("List is full.");
        list[length++] = item;
    }

    void removeAt(int location) {
        if (location < 0 || location >= length) {
            throw out_of_range("Invalid location for removal.");
        }
        for (int i = location; i < length - 1; ++i) {
            list[i] = list[i + 1];
        }
        --length;
    }

    void retrieveAt(int location, T& retItem) const {
        if (location < 0 || location >= length) {
            throw out_of_range("Invalid location for retrieval.");
        }
        retItem = list[location];
    }

    void replaceAt(int location, const T& repItem) {
        if (location < 0 || location >= length) {
            throw out_of_range("Invalid location for replacement.");
        }
        list[location] = repItem;
    }

    void clearList() { length = 0; }

    void selectionSort(function<bool(const T&, const T&)> comp =
                       [](const T& a, const T& b) { return a < b; }) {
        for (int i = 0; i < length - 1; ++i) {
            int minIdx = i;
            for (int j = i + 1; j < length; ++j) {
                if (comp(list[j], list[minIdx])) {
                    minIdx = j;
                }
            }
            if (minIdx != i) {
                swap(list[i], list[minIdx]);
            }
        }
    }
};

#endif