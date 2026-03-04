#include "common_tools/timer/timer.h"

namespace common_tools {

Timer::Timer(const std::string& name)
    : name_(name)
    , start_time_(Clock::now())
    , stop_time_(start_time_)
{
}

void Timer::start()
{
    running_ = true;
    start_time_ = Clock::now();
}

void Timer::stop()
{
    stop_time_ = Clock::now();
    running_ = false;
}

void Timer::reset()
{
    start_time_ = Clock::now();
    stop_time_ = start_time_;
    running_ = false;
}

double Timer::elapsed_s() const
{
    return elapsed_ns() / 1e9;
}

double Timer::elapsed_ms() const
{
    return elapsed_ns() / 1e6;
}

double Timer::elapsed_us() const
{
    return elapsed_ns() / 1e3;
}

double Timer::elapsed_ns() const
{
    TimePoint end = running_ ? Clock::now() : stop_time_;
    return static_cast<double>(
        std::chrono::duration_cast<std::chrono::nanoseconds>(end - start_time_).count());
}

bool Timer::is_running() const
{
    return running_;
}

const std::string& Timer::name() const
{
    return name_;
}

} // namespace common_tools
