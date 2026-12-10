/*
 *
 */
#pragma once
#include "access_record.h"
#include <map>
#include <cassert>

namespace Access_record
{

template <typename T, unsigned NUM_WEEKS>
unsigned get_oldest_in_week(std::map<unsigned, Record<T, NUM_WEEKS> *>, unsigned w);

// @pre records is not empty.
template <typename T, unsigned NUM_WEEKS>
unsigned select_record(std::map<unsigned, Record<T, NUM_WEEKS> *> records)
{
    assert(!records.empty());

    // Find the youngest week in which all remaining records are accessed.
    for (unsigned w = 0; w < NUM_WEEKS; ++w)
    {
        std::map<unsigned, Record<T, NUM_WEEKS> *> accessed_records;
        for (const auto &r : records)
        {
            if (r.second->accessed_in_week(w))
            {
                accessed_records.insert(r);
            }
        }

        if (records == accessed_records)
        {
            // All remaining records were accessed this week, so return oldest among them.
            return get_oldest_in_week<>(records, w);
        }

        // Not all remaining records were accessed this week. Remove those
        // that were accessed; check remaining ones in next loop iteration.
        for (const auto &a : accessed_records)
        {
            records.erase(a.first);
        }
    }

    // We exit the loop above iff some unaccessed records remain: return any of them.
    assert(!records.empty());
    return records.begin()->first;
}

// @pre the records were accessed in the week.
template <typename T, unsigned NUM_WEEKS>
unsigned get_oldest_in_week(std::map<unsigned, Record<T, NUM_WEEKS> *> records, unsigned week)
{
    if (records.size() == 1)
    {
        return records.begin()->first;
    }

    // Two or more records were accessed in week: find one of the oldest.
    unsigned oldest = 0;
    unsigned key = 0;
    for (const auto &r : records)
    {
        unsigned una = r.second->unaccessed_age(week);
        if (una > oldest)
        {
            oldest = una;
            key = r.first;
        }
    }
    // There must be a record with unaccessed age > 0.
    return key;
}

// A simpler approach: first calculate age of all records.
// @pre records is not empty.
template <typename T, unsigned NUM_WEEKS>
unsigned select_record_simple(std::map<unsigned, Record<T, NUM_WEEKS> *> records)
{
    // Create age=>key map. If more than 1 record has same age, this retains only 1 of them.
    std::map<unsigned, unsigned> ages; // ages, key.
    for (const auto &r : records)
    {
        unsigned age = r.second->age_plus();
        ages.insert(std::make_pair(age, r.first));
    }

    // Find the oldest.
    unsigned oldest = 0;
    unsigned key = 0;
    for (const auto &a : ages)
    {
        if (a.first > oldest)
        {
            oldest = a.first;
            key = a.second;
        }
    }
    return key;
}

} // namespace Access_record
