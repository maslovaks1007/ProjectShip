#include "Random.h"
#include <chrono>

std::mt19937 rng(static_cast<unsigned int>(
    std::chrono::high_resolution_clock::now().time_since_epoch().count()
    ));

int rnd(int a, int b) {
    std::uniform_int_distribution<int> uid(a, b);
    return uid(rng);
}

double rnd_double(double a, double b) {
    std::uniform_real_distribution<double> urd(a, b);
    return urd(rng);
}

std::vector<int> random_vector(int size, int min_val, int max_val) {
    std::vector<int> vec;
    for (int i = 0; i < size; i++) {
        vec.push_back(rnd(min_val, max_val));
    }
    return vec;
}

std::string random_string(int length) {
    const std::string chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    std::string result;
    for (int i = 0; i < length; i++) {
        result += chars[rnd(0, (int)chars.length() - 1)];
    }
    return result;
}