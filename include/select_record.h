/*
 *
 */
#pragma once
#include "access_record.h"
#include <vector>
#include <cassert>

using namespace std;

namespace Access_record
{

template <typename T, unsigned NUM_WEEKS>
Record<T, NUM_WEEKS> * select_record(vector<Record<T, NUM_WEEKS> *> records)
{
    if (records.empty())
    {
        // Empty input vector.
        return nullptr;
    }
    Record<T, NUM_WEEKS> *first = *records.begin();
    unsigned all_access_week = 0;
    // Find the youngest week in which all records are accessed.
    for (unsigned w = 0; w < NUM_WEEKS; ++w)
    {
        unsigned num_accessed = 0;
        for (auto r : records)
        {
            if (r->accessed_in_week(w))
            {
                ++num_accessed;
            }
        }

        if (num_accessed == records.size())
        {
            // All remaining records were accessed, so break to compare them.
            all_access_week = w;
            break;
        }

        // Not all remaining records were accessed this week; remove those
        // that were accessed and go to next week.
        auto iter = records.begin();
        for (; iter != records.end();)
        {
            // Erase entry iff it was accessed.
            iter = ((*iter)->accessed_in_week(w)) ? records.erase(iter) : ++iter;
        }
    }

    if (records.empty())
    {
        // No records remain because all were accessed, so just choose the first of them.
        return first;
    }

    // The remaining records were accessed in all_access_week.
    unsigned oldest = 0;
    Record<T, NUM_WEEKS> *candidate_record = nullptr;
    for (auto r : records)
    {
        unsigned una = r->unaccessed_age(all_access_week);
        if (una > oldest)
        {
            oldest = una;
            candidate_record = r;
        }
    }
    // There must be a record with unaccessed age > 0.
    assert(candidate_record != nullptr);
    return candidate_record;
}

#if 0
// xxx todo maybe use const iter? The thing we return, will we modify it?
template <typename T, unsigned NUM_WEEKS>
Record<T, NUM_WEEKS> * select_record(vector<Record<T, NUM_WEEKS> *> records)
{
    unsigned all_access_week = 0;
    // Find the youngest week in which all records are accessed.
    for (unsigned w = 0; w < NUM_WEEKS; ++w)
    {
        bool unaccessed = false;
        for (auto r : records)
        {
            if (not r->accessed_in_week(w))
            {
                // A record not accessed, so this is not the week in which all are accessed.
                unaccessed = true;
                break;
            }
        }
        if (not unaccessed)
        {
            // In this week, all records were accessed.
            all_access_week = w;
            break;
        }
    }

    // In the week youngest week in which all records were accessed, find the record with oldest access.
    // All records have been accessed in this week, so we only call unaccessed_age()
    // on records which have been accessed in the week in question.
    unsigned oldest = 0;
    Record<T, NUM_WEEKS> *candidate_record = nullptr;
    for (auto r : records)
    {
        unsigned una = r->unaccessed_age(all_access_week);
        if (una > oldest)
        {
            oldest = una;
            candidate_record = r;
        }
    }
    // There must be a record with unaccessed age > 0.
    assert(candidate_record != nullptr);
    return candidate_record;
}
#endif

} // namespace Access_record
