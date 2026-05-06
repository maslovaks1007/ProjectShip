#ifndef TIMER_H
#define TIMER_H

#include <chrono>
#include <functional>

using namespace std::chrono;

class Timer {
private:
    high_resolution_clock::time_point start_time;

public:
    Timer() : start_time(high_resolution_clock::now()) {}

    void reset() {
        start_time = high_resolution_clock::now();
    }

    long long elapsed_microseconds() const {
        auto end_time = high_resolution_clock::now();
        return duration_cast<microseconds>(end_time - start_time).count();
    }

    long long elapsed_milliseconds() const {
        auto end_time = high_resolution_clock::now();
        return duration_cast<milliseconds>(end_time - start_time).count();
    }
};

// Измерение времени выполнения функции
template<typename Func>
long long measure_time(Func func) {
    Timer timer;
    func();
    return timer.elapsed_microseconds();
}

#endif // TIMER_H