#ifndef TIMER_H
#define TIMER_H

#include <chrono>
#include <functional>

class Timer {
public:
    using Clock = std::chrono::high_resolution_clock;
    using TimePoint = Clock::time_point;
    using Duration = Clock::duration;

    void start() { start_ = Clock::now(); }
    void stop()  { end_   = Clock::now(); }

    long long elapsed_ns() const {
        return std::chrono::duration_cast<std::chrono::nanoseconds>(end_ - start_).count();
    }

    double elapsed_us() const {
        return static_cast<double>(elapsed_ns()) / 1000.0;
    }

    double elapsed_ms() const {
        return static_cast<double>(elapsed_ns()) / 1000000.0;
    }

private:
    TimePoint start_, end_;
};

template<typename Container, typename Operation>
double measure_average(Container& c, Operation op, int repeats = 100) {
    Timer t;
    t.start();
    for (int i = 0; i < repeats; ++i) {
        op(c);
    }
    t.stop();
    return t.elapsed_us() / repeats;
}

template<typename Container, typename InitOp, typename MeasureOp>
double measure_with_reinit(InitOp init_op, MeasureOp measure_op, int repeats = 100) {
    Timer t;
    t.start();
    for (int i = 0; i < repeats; ++i) {
        Container c = init_op();
        measure_op(c);
    }
    t.stop();
    return t.elapsed_us() / repeats;
}

#endif // TIMER_H
