#ifndef MYBINARYSEARCH_H
#define MYBINARYSEARCH_H

#include <vector>
#include <functional>

using namespace std;

namespace MyBinarySearch {

    template<typename T, typename Compare = less<T>>
    int binary_search(const vector<T>& arr, const T& value, Compare comp = Compare()) {
        int left = 0;
        int right = arr.size() - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (arr[mid] == value) {
                return mid;
            }

            if (comp(arr[mid], value)) {
                left = mid + 1;
            }
            else {
                right = mid - 1;
            }
        }

        return -1;
    }

    template<typename T, typename Compare = less<T>>
    int binary_search_recursive_helper(const vector<T>& arr, const T& value,
        int left, int right, Compare comp = Compare()) {
        if (left > right) return -1;

        int mid = left + (right - left) / 2;

        if (arr[mid] == value) return mid;

        if (comp(arr[mid], value)) {
            return binary_search_recursive_helper(arr, value, mid + 1, right, comp);
        }
        else {
            return binary_search_recursive_helper(arr, value, left, mid - 1, comp);
        }
    }

    template<typename T, typename Compare = less<T>>
    int binary_search_recursive(const vector<T>& arr, const T& value, Compare comp = Compare()) {
        return binary_search_recursive_helper(arr, value, 0, arr.size() - 1, comp);
    }
}

#endif // MYBINARYSEARCH_H