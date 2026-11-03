#include "time.h"
#include "threads.h"
#include "tune.h"
#include <algorithm>

namespace Sloth {

int Time::getTimeMs() {
    static const auto epoch = std::chrono::steady_clock::now();
    return (int)std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - epoch).count();
}

void Time::communicate() {
    ponder = Threads::pondering.load(std::memory_order_relaxed);
    timeSet = Threads::timeControlActive.load(std::memory_order_relaxed) ? 1 : 0;
    startTime = Threads::startTimeMs.load(std::memory_order_relaxed);
    stopTime = Threads::stopTimeMs.load(std::memory_order_relaxed);

    if (timeSet == 1 && !ponder && getTimeMs() >= stopTime) {
        Threads::stopFlag.store(true, std::memory_order_relaxed);
    }
}

void Time::allocate() {
    if (moveTime != -1) {
        int budget = std::max(1, moveTime - MoveOverhead);
        softStopTime = stopTime = startTime + budget;
        return;
    }

    int available = std::max(1, time - MoveOverhead);

    int divisor = movesToGo > 0 ? std::min(movesToGo + 2, TmSoftDivisor) : TmSoftDivisor;
    long long soft = available / divisor + (long long)inc * TmIncPct / 100;

    // The hard limit lets an unfinished iteration run on, but never too much of the clock
    long long cap = (long long)available * TmMaxClockPct / 100;
    long long hard = std::min(soft * TmHardPct / 100, cap);
    soft = std::min(soft, hard);

    softStopTime = startTime + (int)std::max(1LL, soft);
    stopTime = startTime + (int)std::max(1LL, hard);
}

} // namespace Sloth
