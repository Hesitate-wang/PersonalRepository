#ifndef COMMON_TOOLS_TIMER_H
#define COMMON_TOOLS_TIMER_H

#include <chrono>
#include <string>

namespace common_tools {

class Timer {
public:
    using Clock = std::chrono::high_resolution_clock;
    using TimePoint = Clock::time_point;

    explicit Timer(const std::string& name = "");

    void start();
    void stop();
    void reset();

    double elapsed_s() const;
    double elapsed_ms() const;
    double elapsed_us() const;
    double elapsed_ns() const;

    bool is_running() const;
    const std::string& name() const;

private:
    std::string name_;
    TimePoint start_time_;
    TimePoint stop_time_;
    bool running_ = false;
};

} // namespace common_tools

#endif // COMMON_TOOLS_TIMER_H
