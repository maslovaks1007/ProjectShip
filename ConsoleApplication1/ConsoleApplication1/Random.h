#ifndef RANDOM_H
#define RANDOM_H

#include <random>
#include <vector>
#include <string>

extern std::mt19937 rng;
int rnd(int a, int b);
double rnd_double(double a, double b);
std::vector<int> random_vector(int size, int min_val, int max_val);
std::string random_string(int length);

#endif // RANDOM_H