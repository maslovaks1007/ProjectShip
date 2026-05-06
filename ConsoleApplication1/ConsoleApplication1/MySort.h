#ifndef MYSORT_H
#define MYSORT_H

#include <vector>
#include <algorithm>
#include <functional>

using namespace std;

namespace MySort {

    template<typename T, typename Compare = less<T>>
    void bubble_sort(vector<T>& arr, Compare comp = Compare()) {
        int n = arr.size();
        for (int i = 0; i < n - 1; i++) {
            bool swapped = false;
            for (int j = 0; j < n - i - 1; j++) {
                if (comp(arr[j + 1], arr[j])) {
                    swap(arr[j], arr[j + 1]);
                    swapped = true;
                }
            }
            if (!swapped) break;
        }
    }

    template<typename T, typename Compare = less<T>>
    void insertion_sort(vector<T>& arr, Compare comp = Compare()) {
        int n = arr.size();
        for (int i = 1; i < n; i++) {
            T key = arr[i];
            int j = i - 1;
            while (j >= 0 && comp(key, arr[j])) {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = key;
        }
    }

    template<typename T, typename Compare = less<T>>
    void merge(vector<T>& arr, int left, int mid, int right, vector<T>& temp, Compare comp) {
        int i = left, j = mid + 1, k = left;

        while (i <= mid && j <= right) {
            if (comp(arr[i], arr[j])) {
                temp[k++] = arr[i++];
            }
            else {
                temp[k++] = arr[j++];
            }
        }

        while (i <= mid) temp[k++] = arr[i++];
        while (j <= right) temp[k++] = arr[j++];

        for (i = left; i <= right; i++) {
            arr[i] = temp[i];
        }
    }

    template<typename T, typename Compare = less<T>>
    void merge_sort_helper(vector<T>& arr, int left, int right, vector<T>& temp, Compare comp) {
        if (left >= right) return;
        int mid = left + (right - left) / 2;
        merge_sort_helper(arr, left, mid, temp, comp);
        merge_sort_helper(arr, mid + 1, right, temp, comp);
        merge(arr, left, mid, right, temp, comp);
    }

    template<typename T, typename Compare = less<T>>
    void merge_sort(vector<T>& arr, Compare comp = Compare()) {
        vector<T> temp(arr.size());
        merge_sort_helper(arr, 0, arr.size() - 1, temp, comp);
    }

    template<typename T, typename Compare = less<T>>
    int partition(vector<T>& arr, int low, int high, Compare comp) {
        T pivot = arr[high];
        int i = low - 1;

        for (int j = low; j < high; j++) {
            if (comp(arr[j], pivot)) {
                i++;
                swap(arr[i], arr[j]);
            }
        }
        swap(arr[i + 1], arr[high]);
        return i + 1;
    }

    template<typename T, typename Compare = less<T>>
    void quick_sort_helper(vector<T>& arr, int low, int high, Compare comp) {
        if (low < high) {
            int pi = partition(arr, low, high, comp);
            quick_sort_helper(arr, low, pi - 1, comp);
            quick_sort_helper(arr, pi + 1, high, comp);
        }
    }

    template<typename T, typename Compare = less<T>>
    void quick_sort(vector<T>& arr, Compare comp = Compare()) {
        quick_sort_helper(arr, 0, arr.size() - 1, comp);
    }

    template<typename T, typename Compare = less<T>>
    void heapify(vector<T>& arr, int n, int i, Compare comp) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n && comp(arr[largest], arr[left])) {
            largest = left;
        }
        if (right < n&& comp(arr[largest], arr[right])) {
            largest = right;
        }

        if (largest != i) {
            swap(arr[i], arr[largest]);
            heapify(arr, n, largest, comp);
        }
    }

    template<typename T, typename Compare = less<T>>
    void heap_sort(vector<T>& arr, Compare comp = Compare()) {
        int n = arr.size();

        for (int i = n / 2 - 1; i >= 0; i--) {
            heapify(arr, n, i, comp);
        }

        for (int i = n - 1; i > 0; i--) {
            swap(arr[0], arr[i]);
            heapify(arr, i, 0, comp);
        }
    }
}

#endif // MYSORT_H