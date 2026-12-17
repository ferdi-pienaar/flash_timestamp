# Introduction
The purpose is to identify objects in memory that have not been accessed recently, where the memory has the properties of flash memory:
- We keep the objects and the time records in a type of memory that is limited, and that we don't want to overwrite needlessly.
- Setting memory bits to 1 must be done in sectors consisting of multiple words, whereas clearing bits can be done on a single word or byte.
- You rarely if ever modify an object, just create and delete them. But to keep track of recent accesses, you do have to write something, so you want that to be as cheap as possible: it must be fast (so only clear a bit or some bits, not set to 1) and you want to avoid writing too much (so a single bit).

Each object has 2 bytes that record accesses during the last 2 8-days. The older one is complete, the more recent one covers the days since the beginning of this week.

There are two types of memory write required to keep the timestamps used to determine which record was least-recently-accessed:
1. When the object is accessed, the bit corresponding to the current day-of-week is set to 0.
2. There's a process that runs weekly that copies this week to last week (discarding last week), and sets to 1 the bits corresponding to the week that is just starting.

Thus, when objects are accessed, bits are only cleared, not set. The process that requires sector-wide memory accesses runs periodically at larger intervals, e.g. weekly.

The actual time interval corresponding to a 'day' is configurable. The lenght of a 'week' is also configurable -- is it 8, or 16, etc 'days'. Instead of days, you could think in terms of 'minutes' in a 64-minute 'hour', or 'days' in a 368-day 'year'.

# Selecting the least-recently-accessed record
This project implements two ways of selecting the least-recently-accessed records. The more complex approach may perform better than the simpler one, depending on factors such as the number of records and the speed of memory reads.
## Simple approach
The simple approach is to calculate the ages of all the records and choose the oldest one. This is implemented by the function select_record_simple().

## More complex approach with fewer memory reads
In the more complex approach implemented by the function select_record(), we don't check the individual bits in a record until necessary.
1. Start with most recent week, and repeat the following steps:
   1. If all remaining records are accessed in this week, find the oldest of the remaining records and return it, thus leaving the loop.
   2. else (not all are accesed this week), remove those that were accessed this week (leaving at least 1).
   3. if last week, exit the loop
   4. else (not final week) increment week (older) and return to 1 above with non-empty vector of records.
2. We exited loop above because last week reached, it means the remaining records were not accessed, so return any of them.

Cases for this algorithm:
- All records accessed in week 0 (newest): In week 0, because all are accessed, compare ages of records and return oldest.
- Some records accessed in week 0, the remainder in week 1: week 0, remove the records accessed in week 0; week 1: all remaining records accessed in this week, so compare ages of remaining records and return oldest.
- Some records accessed in week 0, some in week 1, some not at all: week 0, remove the records accessed in week 0; week 1, remove the records accessed in week 1, and exit the loop because last week reached. Return any remaining record, i.e. an unaccessed one.
- No records accessed: week 0, remove nothing; week 1, remove nothing; exit the loop because last week reached. Return any remaining record, i.e. an unaccessed one.

Note that we always exit the loop with some remaining records.
