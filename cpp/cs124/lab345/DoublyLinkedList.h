#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <iostream>
#include <functional>

using namespace std;

template <typename T>
class DoublyLinkedList {
public:
    struct Node {
        T data;
        Node* next;
        Node* back;
        explicit Node(const T& d) : data(d), next(nullptr), back(nullptr) {}
    };

    class Iterator {
    private:
        Node* current;
    public:
        explicit Iterator(Node* n = nullptr) : current(n) {}
        T& operator*() { return current->data; }
        Node* getNode() const { return current; }
        bool isValid() const { return current != nullptr; }
        Iterator& operator++() { if (current) current = current->next; return *this; }
        Iterator& operator--() { if (current) current = current->back; return *this; }
        bool operator!=(const Iterator& o) const { return current != o.current; }
    };

private:
    Node* head;
    Node* tail;
    Node* currentNav;
    int count;

    Node* partition(Node* low, Node* high, function<bool(const T&, const T&)> comp) {
        T pivot = high->data;
        Node* i = low->back;
        for (Node* j = low; j != high; j = j->next) {
            if (comp(j->data, pivot)) {
                i = (i == nullptr) ? low : i->next;
                swap(i->data, j->data);
            }
        }
        i = (i == nullptr) ? low : i->next;
        swap(i->data, high->data);
        return i;
    }

    void quickSortRec(Node* low, Node* high, function<bool(const T&, const T&)> comp) {
        if (high != nullptr && low != high && low != high->next) {
            Node* p = partition(low, high, comp);
            quickSortRec(low, p->back, comp);
            quickSortRec(p->next, high, comp);
        }
    }

    Node* getMiddle(Node* start, Node* last) const {
        if (start == nullptr) return nullptr;
        Node* slow = start;
        Node* fast = start->next;
        while (fast != last) {
            fast = fast->next;
            if (fast != last) {
                slow = slow->next;
                fast = fast->next;
            }
        }
        return slow;
    }

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), currentNav(nullptr), count(0) {}
    ~DoublyLinkedList() { clear(); }

    void clear() {
        Node* cur = head;
        while (cur) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        head = tail = currentNav = nullptr;
        count = 0;
    }

    int size() const { return count; }
    Node* getHead() const { return head; }
    Node* getTail() const { return tail; }
    Iterator begin() const { return Iterator(head); }
    Iterator end() const { return Iterator(nullptr); }

    void insertEnd(const T& item) {
        Node* n = new Node(item);
        if (!head) {
            head = tail = currentNav = n;
        } else {
            tail->next = n;
            n->back = tail;
            tail = n;
        }
        ++count;
    }

    bool removeNode(Node* target) {
        if (!target) return false;
        if (target == head) head = target->next;
        if (target == tail) tail = target->back;
        if (target->next) target->next->back = target->back;
        if (target->back) target->back->next = target->next;
        if (currentNav == target) currentNav = head;
        delete target;
        --count;
        return true;
    }

    Node* moveFirst()    { currentNav = head; return currentNav; }
    Node* moveLast()     { currentNav = tail; return currentNav; }
    Node* moveNext()     { if (currentNav && currentNav->next) currentNav = currentNav->next; return currentNav; }
    Node* movePrevious() { if (currentNav && currentNav->back) currentNav = currentNav->back; return currentNav; }
    Node* getCurrent() const { return currentNav; }

    void quickSort(function<bool(const T&, const T&)> comp) {
        quickSortRec(head, tail, comp);
    }

    Node* binarySearch(const T& target,
                       function<bool(const T&, const T&)> eq,
                       function<bool(const T&, const T&)> lt) const {
        Node* start = head;
        Node* last = nullptr;
        do {
            Node* mid = getMiddle(start, last);
            if (!mid) return nullptr;
            if (eq(mid->data, target)) return mid;
            if (lt(mid->data, target)) start = mid->next;
            else last = mid;
        } while (last == nullptr || last != start);
        return nullptr;
    }
};

#endif