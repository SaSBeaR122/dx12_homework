#include "Timer.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

Timer::Timer()
{
    LARGE_INTEGER freq = {};
    QueryPerformanceFrequency(&freq);
    m_secondsPerCount = 1.0 / static_cast<double>(freq.QuadPart);
    Reset();
}

void Timer::Reset()
{
    LARGE_INTEGER curr = {};
    QueryPerformanceCounter(&curr);
    m_baseTime = curr.QuadPart;
    m_prevTime = curr.QuadPart;
    m_deltaTime = 0.0;
    m_totalTime = 0.0;
}

void Timer::Tick()
{
    LARGE_INTEGER curr = {};
    QueryPerformanceCounter(&curr);

    m_deltaTime = static_cast<double>(curr.QuadPart - m_prevTime) * m_secondsPerCount;
    if (m_deltaTime < 0.0)
    {
        m_deltaTime = 0.0;
    }

    m_prevTime = curr.QuadPart;
    m_totalTime = static_cast<double>(curr.QuadPart - m_baseTime) * m_secondsPerCount;
}
