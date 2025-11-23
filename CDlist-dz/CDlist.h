#pragma once
#include <iostream>
using namespace std;

template<typename T>
struct Node {
    T data;
    Node* prev;
    Node* next;
    Node(const T& data, Node* prev = nullptr, Node* next = nullptr)
        : data(data), prev(prev), next(next) {
    }
};

template<typename T>
class CDList {
private:
    Node<T>* head;
    Node<T>* tail;
    size_t size;

    void CopyFrom(const CDList<T>& other) {
        Node<T>* cur = other.head;
        while (cur) {
            AddTail(cur->data);
            cur = cur->next;
        }
    }

public:
    CDList() : head(nullptr), tail(nullptr), size(0) {}

    CDList(const CDList<T>& other) : head(nullptr), tail(nullptr), size(0) {
        CopyFrom(other);
    }

    CDList<T>& operator=(const CDList<T>& other) {
        if (this != &other) {
            Clear();
            CopyFrom(other);
        }
        return *this;
    }

    ~CDList() {
        Clear();
    }

    size_t GetSize() const { return size; }


    void AddHead(const T& data) {
        Node<T>* node = new Node<T>(data, nullptr, head);
        if (!head) head = tail = node;
        else head->prev = node;
        head = node;
        size++;
    }

    void AddTail(const T& data) {
        Node<T>* node = new Node<T>(data, tail, nullptr);
        if (!tail) head = tail = node;
        else tail->next = node;
        tail = node;
        size++;
    }


    void RemoveHead() {
        if (!head) return;
        Node<T>* temp = head;
        head = head->next;
        if (head) head->prev = nullptr;
        else tail = nullptr;
        delete temp;
        size--;
    }


    void RemoveTail() {
        if (!tail) return;
        Node<T>* temp = tail;
        tail = tail->prev;
        if (tail) tail->next = nullptr;
        else head = nullptr;
        delete temp;
        size--;
    }


    void Clear() {
        while (head) RemoveHead();
    }


    bool Remove(const T& value) {
        Node<T>* cur = head;
        while (cur) {
            if (cur->data == value) {
                if (cur == head) RemoveHead();
                else if (cur == tail) RemoveTail();
                else {
                    cur->prev->next = cur->next;
                    cur->next->prev = cur->prev;
                    delete cur;
                    size--;
                }
                return true;
            }
            cur = cur->next;
        }
        return false;
    }


    void PrintLeftToRight() const {
        Node<T>* cur = head;
        while (cur) {
            cout << cur->data << " ";
            cur = cur->next;
        }
        cout << endl;
    }

    void PrintRightToLeft() const {
        Node<T>* cur = tail;
        while (cur) {
            cout << cur->data << " ";
            cur = cur->prev;
        }
        cout << endl;
    }

    bool InsertBefore(const T& before, const T& data) {
        Node<T>* cur = head;
        while (cur) {
            if (cur->data == before) {
                if (cur == head) {
                    AddHead(data);
                }
                else {
                    Node<T>* node = new Node<T>(data, cur->prev, cur);
                    cur->prev->next = node;
                    cur->prev = node;
                    size++;
                }
                return true;
            }
            cur = cur->next;
        }
        return false;
    }


    bool InsertAfter(const T& after, const T& data) {
        Node<T>* cur = head;
        while (cur) {
            if (cur->data == after) {
                if (cur == tail) {
                    AddTail(data);
                }
                else {
                    Node<T>* node = new Node<T>(data, cur, cur->next);
                    cur->next->prev = node;
                    cur->next = node;
                    size++;
                }
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    // --- Заміна ---
    int Replace(const T& oldValue, const T& newValue) {
        int count = 0;
        Node<T>* cur = head;
        while (cur) {
            if (cur->data == oldValue) {
                cur->data = newValue;
                count++;
            }
            cur = cur->next;
        }
        return count;
    }

    // --- Реверс ---
    void Reverse() {
        Node<T>* cur = head;
        Node<T>* temp = nullptr;
        while (cur) {
            temp = cur->prev;
            cur->prev = cur->next;
            cur->next = temp;
            cur = cur->prev;
        }
        if (temp) {
            temp = temp->prev;
            tail = head;
            head = temp;
        }
    }

    // --- Оператор + (конкатенація) ---
    CDList<T> operator+(const CDList<T>& other) const {
        CDList<T> result(*this);
        Node<T>* cur = other.head;
        while (cur) {
            result.AddTail(cur->data);
            cur = cur->next;
        }
        return result;
    }

    // --- Оператор * (перетин без повторів) ---
    CDList<T> operator*(const CDList<T>& other) const {
        CDList<T> result;
        Node<T>* cur = head;
        while (cur) {
            Node<T>* o = other.head;
            while (o) {
                if (cur->data == o->data) {
                    if (!result.Contains(cur->data))
                        result.AddTail(cur->data);
                }
                o = o->next;
            }
            cur = cur->next;
        }
        return result;
    }

    // Допоміжний метод
    bool Contains(const T& value) const {
        Node<T>* cur = head;
        while (cur) {
            if (cur->data == value) return true;
            cur = cur->next;
        }
        return false;
    }
};
