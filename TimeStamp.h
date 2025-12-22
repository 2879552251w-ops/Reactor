#pragma once
#include <sys/time.h>
#include <string>
#include <ctime>
#include <cstdio>
#include <inttypes.h>

class TimeStamp {
public:
    TimeStamp();
    explicit TimeStamp(int64_t usecsSinceEpoch);
    int64_t toint() const;
    std::string tostring() const;

private:
    int64_t time_;  // 微秒级时间戳
};

inline TimeStamp::TimeStamp() {
    timeval t;
    gettimeofday(&t, nullptr);
    time_ = static_cast<int64_t>(t.tv_sec) * 1000000 + t.tv_usec;
}

inline TimeStamp::TimeStamp(int64_t usecsSinceEpoch)
    : time_(usecsSinceEpoch) {}

inline int64_t TimeStamp::toint() const {
    return time_;
}

inline std::string TimeStamp::tostring() const {
    // 拆分为秒与微秒部分
    time_t seconds = static_cast<time_t>(time_ / 1000000);
    int microseconds = static_cast<int>(time_ % 1000000);

    struct tm tm_time;
    localtime_r(&seconds, &tm_time);  // 线程安全

    char buf[64];
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d %02d:%02d:%02d.%06d",
             tm_time.tm_year + 1900, tm_time.tm_mon + 1, tm_time.tm_mday,
             tm_time.tm_hour, tm_time.tm_min, tm_time.tm_sec, microseconds);

    return std::string(buf);
}
