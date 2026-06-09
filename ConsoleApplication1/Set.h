#ifndef _SET_H_
#define _SET_H_

#include <cctype>
#include <iostream>
#include <stdexcept>

using namespace std;

template <typename T = int>
class Set {
private:
    class Node {
    public:
        T data;
        Node* next;

        Node(T d, Node* n = nullptr) : data(d), next(n) {}
    };

    Node* begin;

public:
    Set() : begin(nullptr) {}

    ~Set() {
        free();
    }

    Set(const Set& s) : begin(nullptr) {
        copyFrom(s);
    }

    Set& operator=(const Set& s) {
        if (&s != this) {
            free();
            copyFrom(s);
        }
        return *this;
    }

    bool isEmpty() const {
        return begin == nullptr;
    }

    bool inSet(T v) const {
        Node* tmp = begin;
        while (tmp) {
            if (tmp->data == v) return true;
            tmp = tmp->next;
        }
        return false;
    }

    void insert(T d) {
        if (inSet(d)) {
            cout << "Already in set, not added" << endl;
            return;
        }

        try {
            begin = new Node(d, begin);
        }
        catch (const bad_alloc&) {
            cerr << "Memory error, no insert" << endl;
            throw;
        }
    }

    void free() {
        while (begin) {
            Node* tmp = begin->next;
            delete begin;
            begin = tmp;
        }
        begin = nullptr;
    }

    void copyFrom(const Set& s) {
        Node* tmp = s.begin;
        while (tmp) {
            insert(tmp->data);
            tmp = tmp->next;
        }
    }

    T pop() {
        if (isEmpty()) {
            throw out_of_range("No elements in set");
        }

        Node* tmp = begin;
        begin = begin->next;
        T d = tmp->data;
        delete tmp;
        return d;
    }

    void print(ostream& os) const {
        Node* tmp = begin;
        while (tmp) {
            os << tmp->data << " ";
            tmp = tmp->next;
        }
    }

    template <typename U>
    friend ostream& operator<<(ostream& os, const Set<U>& s);

    template <typename U>
    friend Set<U> operator+(const Set<U>& lh, const Set<U>& rh);

    template <typename U>
    friend Set<U> operator-(const Set<U>& lh, const Set<U>& rh);
};

template <typename T>
ostream& operator<<(ostream& os, const Set<T>& s) {
    s.print(os);
    return os;
}

template <typename T>
Set<T> operator+(const Set<T>& lh, const Set<T>& rh) {
    Set<T> S;
    typename Set<T>::Node* tail = nullptr;

    auto append = [&](T value) {
        try {
            typename Set<T>::Node* node = new typename Set<T>::Node(value);
            if (S.begin == nullptr) {
                S.begin = node;
                tail = node;
            }
            else {
                tail->next = node;
                tail = node;
            }
        }
        catch (const bad_alloc&) {
            cerr << "Memory error, no insert" << endl;
            throw;
        }
        };

    typename Set<T>::Node* tmp = lh.begin;
    while (tmp) {
        append(tmp->data);
        tmp = tmp->next;
    }

    tmp = rh.begin;
    while (tmp) {
        if (!S.inSet(tmp->data)) {
            append(tmp->data);
        }
        else {
            cout << "Already in set, not added" << endl;
        }
        tmp = tmp->next;
    }

    return S;
}

template <typename T>
Set<T> operator-(const Set<T>& lh, const Set<T>& rh) {
    Set<T> result;
    typename Set<T>::Node* tmp = lh.begin;

    while (tmp) {
        if (!rh.inSet(tmp->data)) {
            result.insert(tmp->data);
        }
        tmp = tmp->next;
    }

    return result;
}

template <>
inline bool Set<char>::inSet(char v) const {
    char searched = static_cast<char>(tolower(static_cast<unsigned char>(v)));
    Node* tmp = begin;

    while (tmp) {
        char stored = static_cast<char>(tolower(static_cast<unsigned char>(tmp->data)));
        if (stored == searched) return true;
        tmp = tmp->next;
    }

    return false;
}

template <>
inline void Set<char>::insert(char d) {
    if (inSet(d)) {
        cout << "Already in set, not added" << endl;
        return;
    }

    try {
        begin = new Node(d, begin);
    }
    catch (const bad_alloc&) {
        cerr << "Memory error, no insert" << endl;
        throw;
    }
}

#endif //_SET_H_
