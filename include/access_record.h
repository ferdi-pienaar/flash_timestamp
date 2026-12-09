/*
 *
 */
#pragma once
#include <array>
#include <climits> // CHAR_BIT, i.e. 8.

namespace Access_record
{

template <typename T, unsigned NUM_WEEKS = 2>
class Record
{
public:
    Record();
    void access(unsigned day);
    unsigned age(unsigned day) const;
    bool accessed_in_week(unsigned w) const { return (record[w] != static_cast<T>(~0)); }
    unsigned unaccessed_age(unsigned w) const;
    void weekly();
    static constexpr unsigned DAYS_PER_WEEK = CHAR_BIT * sizeof(T);

private:
    std::array<T, NUM_WEEKS> record; // bitmaps.
};

template <typename T, unsigned NUM_WEEKS>
Record<T, NUM_WEEKS>::Record()
{
    for (auto &r : record)
    {
        r = ~0;
    }
}

template <typename T, unsigned NUM_WEEKS>
void Record<T, NUM_WEEKS>::access(unsigned day)
{
    // Clear bit corresponding to the day in this week.
    record[0] &= ~(0x1 << day);
}

// Return the minimum number of days since last access.
template <typename T, unsigned NUM_WEEKS>
unsigned Record<T, NUM_WEEKS>::age(unsigned day) const
{
    // We want the least effort to find the oldest, so start with oldest week.
    for (int w = NUM_WEEKS - 1; w >= 0; --w)
    {
        if (record[w] == static_cast<T>(~0))
        {
            // No access this week, continue to more recent.
            continue;
        }
        unsigned una = oldest_unaccessed_day(record[w]);
        return w * DAYS_PER_WEEK + day - una + 1;
    }
    // Not accessed in any week.
    return (NUM_WEEKS - 1) * DAYS_PER_WEEK + day;
}

// Number of days unaccessed -- larger number is older.
// @pre the result is undefined if no day was accessed, so
//      only call this for week in which the record was accessed.
// Output values:
//  31: day 0 was accessed
//  ..
//  0: day 31 was accessed.
// Operations: invert, mask, clz.
template <typename T, unsigned NUM_WEEKS>
unsigned Record<T, NUM_WEEKS>::unaccessed_age(unsigned week) const
{
    unsigned access_days_bits = static_cast<T>(~record[week]); // bitmap of days of week that were accessed.
    unsigned leading_unaccessed = __builtin_clz(access_days_bits);
    return leading_unaccessed;
}

// At the end of the week, this week becomes last week, and this week is unaccessed.
template <typename T, unsigned NUM_WEEKS>
void Record<T, NUM_WEEKS>::weekly()
{
    record[1] = record[0];
    record[0] = ~0;
}

} // namespace Access_record
