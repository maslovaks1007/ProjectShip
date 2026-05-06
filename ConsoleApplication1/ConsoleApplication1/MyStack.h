#ifndef MYSTACK_H
#define MYSTACK_H

#include <vector>
#include <stdexcept>

using namespace std;

// Собственная реализация стека на векторе
template<typename T>
class MyStack {
private:
    vector<T> data;

public:
    MyStack() = default;

    void push(const T& value) {
        data.push_back(value);
    }

    void pop() {
        if (empty()) {
            throw runtime_error("Stack is empty");
        }
        data.pop_back();
    }

    T& top() {
        if (empty()) {
            throw runtime_error("Stack is empty");
        }
        return data.back();
    }

    const T& top() const {
        if (empty()) {
            throw runtime_error("Stack is empty");
        }
        return data.back();
    }

    bool empty() const {
        return data.empty();
    }

    size_t size() const {
        return data.size();
    }

    void clear() {
        data.clear();
    }
};

#endif // MYSTACK_H