#ifndef MYQUEUE_H
#define MYQUEUE_H

#include <vector>
#include <stdexcept>

using namespace std;

// Собственная реализация очереди на векторе (кольцевая)
template<typename T>
class MyQueue {
private:
    vector<T> data;
    size_t head;
    size_t tail;
    size_t capacity;
    size_t count;

    void resize() {
        size_t new_capacity = capacity * 2;
        vector<T> new_data(new_capacity);

        for (size_t i = 0; i < count; i++) {
            new_data[i] = data[(head + i) % capacity];
        }

        data = std::move(new_data);
        head = 0;
        tail = count;
        capacity = new_capacity;
    }

public:
    MyQueue() : capacity(16), head(0), tail(0), count(0) {
        data.resize(capacity);
    }

    explicit MyQueue(size_t cap) : capacity(cap), head(0), tail(0), count(0) {
        data.resize(capacity);
    }

    void push(const T& value) {
        if (count == capacity) {
            resize();
        }
        data[tail] = value;
        tail = (tail + 1) % capacity;
        count++;
    }

    void pop() {
        if (empty()) {
            throw runtime_error("Queue is empty");
        }
        head = (head + 1) % capacity;
        count--;
    }

    T& front() {
        if (empty()) {
            throw runtime_error("Queue is empty");
        }
        return data[head];
    }

    const T& front() const {
        if (empty()) {
            throw runtime_error("Queue is empty");
        }
        return data[head];
    }

    T& back() {
        if (empty()) {
            throw runtime_error("Queue is empty");
        }
        size_t back_index = (tail + capacity - 1) % capacity;
        return data[back_index];
    }

    bool empty() const {
        return count == 0;
    }

    size_t size() const {
        return count;
    }

    void clear() {
        head = 0;
        tail = 0;
        count = 0;
    }
};

#endif // MYQUEUE_H