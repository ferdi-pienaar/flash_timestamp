# Introduction
The purpose is to identify entities that have not been accessed recently. But maybe we can also support things like finding the newest...

Each object has 2 bytes that record accesses during the last 2 8-days. The older one is complete, the more recent one covers the days since the beginning of this week.

The actual time interval corresponding to a 'day' is configurable. The lenght of a 'week' is also configurable -- is it 8, or 16, etc 'days'. Instead of days, you could think in terms of 'minutes' in a 64-minute 'hour', or 'days' in a 368-day 'year'.

When the object is accessed, the bit corresponding to the current day-of-week is set.

There's a process that runs weekly that copies this week to last week (discarding last week), and clears this week. If we cover more than 1 week, copy the whole block back 1 week, discarding the oldest one.

We can assume that the time record is part of the object, stored in the same memory, or we can have a more complicated way of associating objects with their records and vice-versa, e.g.:
Each object has a pointer to its record. The array of records is stored in special part of memory. To go from record to object, we have an array of pointers to object that we can index with the same index as the records, pointing to the corresponding object.

The memory has a special property: we can clear all the bits in a sector, but individual bits can only be set, not cleared. When objects are accessed, bits are only set, not cleared. Once a week we perform the special process that requires clearing as well as setting of bits.

The potential number of objects is known in advance, since it's determined by the memory that stores objects.

# Selecting an old one
We could just get all the ages, sort them, and choose the oldest one. Is there a reason to try something else?

Since there's a max age, as soon as we find one with that age, there's no need to sort or look further: we have our candidate.

If not, there's a new max age, as soon as we find one with that age, etc.

In the following approach, we don't check the individual bits in a record until necessary.
1. Start with most recent week.
   1. If all remaining records are accessed in this week, find the oldest of the remaining records and return it, thus leaving the loop.
   2. else (not all are accesed this week), remove those that were accessed this week (leaving at least 1).
   3. if last week, exit
   4. else (not final week) increment week (older) and return to 1 above with non-empty vector of records.
2. We exited loop above because last week reached, it means the remaining records were not accessed, so return any of them.

Cases for this algorithm:
- All records accessed in week 0 (newest): In week 0, because all are accessed, compare ages of records and return oldest.
- Some records accessed in week 0, the remainder in week 1: week 0, remove the records accessed in week 0; week 1: all remaining records accessed in this week, so compare ages of remaining records and return oldest.
- Some records accessed in week 0, some in week 1, some not at all: week 0, remove the records accessed in week 0; week 1, remove the records accessed in week 1, and exit the loop because last week reached. Return any remaining record, i.e. an unaccessed one.
- No records accessed: week 0, remove nothing; week 1, remove nothing; exit the loop because last week reached. Return any remaining record, i.e. an unaccessed one.

Note that we always exit the loop with some remaining records.

## Another approach
To select the oldest by visiting records one by one, pass the current oldest is tuple (age, pointer to record). If latest is older, replace the tuple.

# The rationale and example application
The rationale for this implementation:
- We keep the objects and the time records in a type of memory that is limited, and that we don't want to overwrite needlessly.
- The clearing of the memory is done in blocks, and is slower than setting bits.
- You rarely if ever modify object, just create and delete them. But to keep track of recent accesses, you do have to write something, so you want that to be as cheap as possible: it must be fast (so only set a bit or some bits, not clear) and you want to avoid writing too much (so a single bit).

Typically, the memory is flash. We store records in flash, where they are locally accessible. When we create a new one, we evict one of the oldest ones, the assumption being that this one is less likely to be needed again (soon).

