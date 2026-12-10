/*
 */
#include "periodic.h"
#include "client.h"
#include <chrono>
#include <iostream>
#include "access_record.h"

using namespace std;
using namespace std::chrono;
using namespace Access_record;

// A 'day' is the interval covered by 1 bit in the access record.
constexpr unsigned SECONDS_PER_DAY = 10;

void Periodic::start()
{
    m_thread = thread(&Periodic::thread_entry, this);
}

void Periodic::thread_entry()
{
    while (true)
    {
        auto next_day_start = steady_clock::now() + seconds(SECONDS_PER_DAY);
        daily();
        std::this_thread::sleep_until(next_day_start);
    }
}

void Periodic::daily()
{
    m_day_of_week = (m_day_of_week + 1) % Example_record_type::DAYS_PER_WEEK;
    if (m_day_of_week == 0)
    {
        weekly();
    }
}

void Periodic::weekly()
{
    for (auto &cl : m_clients)
    {
        cl.access.weekly();
    }
}
