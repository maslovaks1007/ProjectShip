#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <stack>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <chrono>
#include <cmath>
#include "Random.h"
#include "Timer.h"
#include "MyStack.h"
#include "MyQueue.h"
#include "MyHashTable.h"
#include "MySort.h"
#include "MyBinarySearch.h"

using namespace std;

void print_separator(int width) {
    cout << string(width, '—') << "\n";
}

void print_header(const string& title) {
    cout << "\n";
    cout << "  " << title << "\n";
    cout <<  "\n";
}

// ========== 1. Сравнение стеков (Stack) ==========
void compare_stacks() {
    print_header("1. Сравнение стеков (Stack)");

    vector<int> sizes = { 1000, 10000, 50000, 100000 };

    cout << left << setw(15) << "Операция"
        << setw(15) << "Размер"
        << setw(20) << "std::stack (мкс)"
        << setw(20) << "MyStack (мкс)"
        << "\n";
    print_separator(63);

    for (int size : sizes) {
        long long std_time = measure_time([&]() {
            stack<int> st;
            for (int i = 0; i < size; i++) {
                st.push(i);
            }
            });

        long long my_time = measure_time([&]() {
            MyStack<int> st;
            for (int i = 0; i < size; i++) {
                st.push(i);
            }
            });

        double ratio = static_cast<double>(my_time) / std_time;

        cout << left << setw(15) << "push"
            << setw(15) << size
            << setw(20) << std_time
            << setw(20) << my_time
            << "\n";
    }

    cout << "\n";
    for (int size : sizes) {
        stack<int> std_stack;
        MyStack<int> my_stack;

        for (int i = 0; i < size; i++) {
            std_stack.push(i);
            my_stack.push(i);
        }

        long long std_time = measure_time([&]() {
            while (!std_stack.empty()) {
                std_stack.pop();
            }
            });

        long long my_time = measure_time([&]() {
            while (!my_stack.empty()) {
                my_stack.pop();
            }
            });

        double ratio = static_cast<double>(my_time) / std_time;

        cout << left << setw(15) << "pop"
            << setw(15) << size
            << setw(20) << std_time
            << setw(20) << my_time
            << "\n";
    }

    cout << "\n";
    for (int size : sizes) {
        stack<int> std_stack;
        MyStack<int> my_stack;
        int result = 0;

        for (int i = 0; i < size; i++) {
            std_stack.push(i);
            my_stack.push(i);
        }

        long long std_time = measure_time([&]() {
            for (int i = 0; i < 10000; i++) {
                result = std_stack.top();
            }
            });

        long long my_time = measure_time([&]() {
            for (int i = 0; i < 10000; i++) {
                result = my_stack.top();
            }
            });

        double ratio = static_cast<double>(my_time) / std_time;

        cout << left << setw(15) << "top"
            << setw(15) << size
            << setw(20) << std_time
            << setw(20) << my_time
            << "\n";
    }
}

// ========== 2. Сравнение очередей (Queue) ==========
void compare_queues() {
    print_header("2. Сравнение очередей (Queue)");

    vector<int> sizes = { 1000, 10000, 50000, 100000 };

    cout << left << setw(15) << "Операция"
        << setw(15) << "Размер"
        << setw(20) << "std::queue (мкс)"
        << setw(20) << "MyQueue (мкс)"
        << "\n";
    print_separator(63);

    for (int size : sizes) {
        long long std_time = measure_time([&]() {
            queue<int> q;
            for (int i = 0; i < size; i++) {
                q.push(i);
            }
            });

        long long my_time = measure_time([&]() {
            MyQueue<int> q;
            for (int i = 0; i < size; i++) {
                q.push(i);
            }
            });

        double ratio = static_cast<double>(my_time) / std_time;

        cout << left << setw(15) << "push"
            << setw(15) << size
            << setw(20) << std_time
            << setw(20) << my_time
            << "\n";
    }

    cout << "\n";
    for (int size : sizes) {
        queue<int> std_queue;
        MyQueue<int> my_queue;

        for (int i = 0; i < size; i++) {
            std_queue.push(i);
            my_queue.push(i);
        }

        long long std_time = measure_time([&]() {
            while (!std_queue.empty()) {
                std_queue.pop();
            }
            });

        long long my_time = measure_time([&]() {
            while (!my_queue.empty()) {
                my_queue.pop();
            }
            });

        double ratio = static_cast<double>(my_time) / std_time;

        cout << left << setw(15) << "pop"
            << setw(15) << size
            << setw(20) << std_time
            << setw(20) << my_time
            << "\n";
    }

    cout << "\n";
    for (int size : sizes) {
        queue<int> std_queue;
        MyQueue<int> my_queue;
        int result = 0;

        for (int i = 0; i < size; i++) {
            std_queue.push(i);
            my_queue.push(i);
        }

        long long std_time = measure_time([&]() {
            for (int i = 0; i < 10000; i++) {
                result = std_queue.front();
            }
            });

        long long my_time = measure_time([&]() {
            for (int i = 0; i < 10000; i++) {
                result = my_queue.front();
            }
            });

        double ratio = static_cast<double>(my_time) / std_time;

        cout << left << setw(15) << "front"
            << setw(15) << size
            << setw(20) << std_time
            << setw(20) << my_time
            << "\n";
    }
}

// ========== 3. Сравнение хэш-таблиц ==========
void compare_hash_tables() {
    print_header("3. Сравнение хэш-таблиц (Hash Table)");

    vector<double> load_factors = { 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9 };
    int table_size = 10007;

    cout << left << setw(15) << "Операция"
        << setw(15) << "Load Factor"
        << setw(20) << "std::umap (мкс)"
        << setw(20) << "MyHashTable (мкс)"
        << "\n";
    print_separator(67);

    for (double lf : load_factors) {
        int num_items = static_cast<int>(table_size * lf);

        long long std_time = measure_time([&]() {
            unordered_map<string, int> umap;
            for (int i = 0; i < num_items; i++) {
                string key = random_string(8);
                umap[key] = i;
            }
            });

        MyHashTable<string, int> mytable(table_size);
        long long my_time = measure_time([&]() {
            for (int i = 0; i < num_items; i++) {
                string key = random_string(8);
                mytable.insert(key, i);
            }
            });

        cout << left << setw(15) << "insert"
            << setw(15) << fixed << setprecision(2) << lf
            << setw(20) << std_time
            << setw(20) << my_time
            << "\n";
    }

    cout << "\n";
    for (double lf : load_factors) {
        int num_items = static_cast<int>(table_size * lf);

        unordered_map<string, int> umap;
        MyHashTable<string, int> mytable(table_size);
        vector<string> keys;

        for (int i = 0; i < num_items; i++) {
            string key = random_string(8);
            keys.push_back(key);
            umap[key] = i;
            mytable.insert(key, i);
        }

        long long std_time_success = measure_time([&]() {
            int value = 0;
            for (const auto& key : keys) {
                auto it = umap.find(key);
                if (it != umap.end()) value = it->second;
            }
            });

        long long my_time_success = measure_time([&]() {
            int value = 0;
            for (const auto& key : keys) {
                mytable.find(key, value);
            }
            });

        long long std_time_fail = measure_time([&]() {
            int value = 0;
            for (int i = 0; i < num_items; i++) {
                string key = random_string(8);
                auto it = umap.find(key);
                if (it != umap.end()) value = it->second;
            }
            });

        long long my_time_fail = measure_time([&]() {
            int value = 0;
            for (int i = 0; i < num_items; i++) {
                string key = random_string(8);
                mytable.find(key, value);
            }
            });

        cout << left << setw(15) << "find(success)"
            << setw(15) << fixed << setprecision(2) << lf
            << setw(20) << std_time_success
            << setw(20) << my_time_success
            << setw(15) << "" << "\n";
        cout << left << setw(15) << "find(fail)"
            << setw(15) << " "
            << setw(20) << std_time_fail
            << setw(20) << my_time_fail
            << setw(15) << "" << "\n";
    }

    cout << "\n";
    for (double lf : load_factors) {
        int num_items = static_cast<int>(table_size * lf);

        unordered_map<string, int> umap;
        MyHashTable<string, int> mytable(table_size);
        vector<string> keys;

        for (int i = 0; i < num_items; i++) {
            string key = random_string(8);
            keys.push_back(key);
            umap[key] = i;
            mytable.insert(key, i);
        }

        long long std_time = measure_time([&]() {
            for (const auto& key : keys) {
                umap.erase(key);
            }
            });

        long long my_time = measure_time([&]() {
            for (const auto& key : keys) {
                mytable.remove(key);
            }
            });

        double ratio = static_cast<double>(my_time) / std_time;

        cout << left << setw(15) << "erase"
            << setw(15) << fixed << setprecision(2) << lf
            << setw(20) << std_time
            << setw(20) << my_time
            << "\n";
    }
}

// ========== 4. Сравнение сортировок ==========
void compare_sorts() {
    print_header("4. Сравнение сортировок (Sorting)");

    vector<int> sizes = { 100, 1000, 5000, 10000 };

    cout << left << setw(12) << "Размер"
        << setw(20) << "std::sort (мкс)"
        << setw(20) << "Merge Sort (мкс)"
        << setw(20) << "Bubble (мкс)" << "\n";
    print_separator(64);

    for (int size : sizes) {
        vector<int> base_arr = random_vector(size, 1, size * 10);

        vector<int> arr1 = base_arr;
        long long std_time = measure_time([&]() {
            sort(arr1.begin(), arr1.end());
            });

        vector<int> arr3 = base_arr;
        long long merge_time = measure_time([&]() {
            MySort::merge_sort(arr3);
            });

        vector<int> arr6 = base_arr;
        long long bubble_time = measure_time([&]() {
            MySort::bubble_sort(arr6);
            });

        cout << left << setw(12) << size
            << setw(20) << std_time
            << setw(20) << merge_time
            << setw(20) << bubble_time << "\n";
    }
}

// ========== 5. Сравнение бинарного поиска ==========
void compare_binary_search() {
    print_header("5. Сравнение бинарного поиска (Binary Search)");

    vector<int> sizes = { 1000, 10000, 50000, 100000 };

    cout << left << setw(12) << "Размер"
        << setw(20) << "std::binary (мкс)"
        << setw(20) << "MyBinary (мкс)"
        << setw(20) << "MyBinaryRec (мкс)"
        << "\n";
    print_separator(70);

    for (int size : sizes) {
        vector<int> arr = random_vector(size, 1, size);
        sort(arr.begin(), arr.end());

        int target = rnd(1, size);

        long long std_time = measure_time([&]() {
            for (int i = 0; i < 10000; i++) {
                bool found = binary_search(arr.begin(), arr.end(), target);
            }
            });

        long long my_time = measure_time([&]() {
            for (int i = 0; i < 10000; i++) {
                int idx = MyBinarySearch::binary_search(arr, target);
            }
            });

        long long my_rec_time = measure_time([&]() {
            for (int i = 0; i < 10000; i++) {
                int idx = MyBinarySearch::binary_search_recursive(arr, target);
            }
            });


        cout << left << setw(12) << size
            << setw(20) << std_time
            << setw(20) << my_time
            << setw(20) << my_rec_time
            << "\n";
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "ЛАБОРАТОРНАЯ РАБОТА 5\n";


    try {
        compare_stacks();
        compare_queues();
        compare_hash_tables();
        compare_sorts();
        compare_binary_search();

    }
    catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
        return 1;
    }

    return 0;
}