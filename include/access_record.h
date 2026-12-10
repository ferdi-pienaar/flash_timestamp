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
    void access(unsigned day_of_week);
    unsigned age(unsigned day_of_week) const;
    unsigned age_plus() const;
    bool accessed_in_week(unsigned w) const { return (record[w] != static_cast<T>(~0)); }
    unsigned unaccessed_age(unsigned w) const;
    void weekly();
    std::array<T, NUM_WEEKS> get_record() const { return record; };
    static constexpr unsigned DAYS_PER_WEEK = CHAR_BIT * sizeof(T);

private:
    unsigned day_last_access(unsigned w) const;

    std::array<T, NUM_WEEKS> record; // bitmaps, index 0 is the most recent week.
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
void Record<T, NUM_WEEKS>::access(unsigned day_of_week)
{
    // Clear bit corresponding to the day in this week.
    record[0] &= ~(0x1 << day_of_week);
}

// Return the number of days since last access, or the minimum number
// of days if we don't retain any record of the last access.
// For comparing one record to another, prefer to use fn age_plus, which
// uses fewer computations but is just as good at comparing the ages of 2 records.
template <typename T, unsigned NUM_WEEKS>
unsigned Record<T, NUM_WEEKS>::age(unsigned day_of_week) const
{
    for (unsigned w = 0; w < NUM_WEEKS; ++w)
    {
        if (accessed_in_week(w))
        {
            return day_of_week + w * DAYS_PER_WEEK - day_last_access(w);
        }
    }
    // Not accessed in any week: it has been at least this many days.
    return day_of_week + (NUM_WEEKS - 1) * DAYS_PER_WEEK;
}

// Return the number of days since last access, plus a constant.
template <typename T, unsigned NUM_WEEKS>
unsigned Record<T, NUM_WEEKS>::age_plus() const
{
    for (unsigned w = 0; w < NUM_WEEKS; ++w)
    {
        if (accessed_in_week(w))
        {
            return w * DAYS_PER_WEEK + unaccessed_age(w);
        }
    }
    // Not accessed in any week: it has been at least this many days.
    return (NUM_WEEKS - 1) * DAYS_PER_WEEK + CHAR_BIT * sizeof(unsigned);
}

// Number of days unaccessed in week -- larger number is older.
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
    unsigned access_days_bitmap = static_cast<T>(~record[week]); // bitmap of accessed days of week.
    return __builtin_clz(access_days_bitmap);
}

// At the end of the week, this week becomes last week, and this week is unaccessed.
template <typename T, unsigned NUM_WEEKS>
void Record<T, NUM_WEEKS>::weekly()
{
    for (unsigned w = NUM_WEEKS - 1; w > 0; --w)
    {
        record[w] = record[w - 1];
    }
    record[0] = ~0;
}

// Most recent day of access in the week.
// 0 means day 0 (first day) of week accessed.
// 7 means day 7 was accessed.
// @pre the result is undefined if no day was accessed, so
//      only call this for week in which the record was accessed.
template <typename T, unsigned NUM_WEEKS>
unsigned Record<T, NUM_WEEKS>::day_last_access(unsigned week) const
{
    return CHAR_BIT * sizeof(unsigned) - unaccessed_age(week) - 1;
}

} // namespace Access_record
