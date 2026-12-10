/*
 */
#include <iostream>
#include "access_record.h"
#include "select_record.h"
#include "gtest/gtest.h"
#include <stdint.h>

using namespace Access_record;
static constexpr unsigned N_WEEKS = 2;
using Week_type = uint8_t;
using Test_record_type = Record<Week_type, N_WEEKS>;

class Access_record_test : public testing::Test
{
protected:
    Test_record_type r;
    Test_record_type r2;
    Test_record_type r3;
    unsigned MAX_UNACCCESSED_WEEK_AGE = CHAR_BIT * sizeof(unsigned) - 1;
};

TEST_F(Access_record_test, access_this_week)
{
    unsigned most_recent = 1;
    r.access(0);
    r.access(most_recent);
    ASSERT_TRUE(r.accessed_in_week(0));
    EXPECT_EQ(r.unaccessed_age(0), MAX_UNACCCESSED_WEEK_AGE - most_recent);
    EXPECT_FALSE(r.accessed_in_week(1));
}

TEST_F(Access_record_test, access_last_week_earlier)
{
    unsigned most_recent = 1;
    r.access(most_recent);
    r.weekly();
    EXPECT_FALSE(r.accessed_in_week(0));
    EXPECT_TRUE(r.accessed_in_week(1));
    EXPECT_EQ(r.unaccessed_age(1), MAX_UNACCCESSED_WEEK_AGE - most_recent);
}

TEST_F(Access_record_test, access_last_week_later)
{
    unsigned most_recent = Test_record_type::DAYS_PER_WEEK - 1; // last day of week.
    r.access(3);
    r.access(most_recent);
    r.weekly();
    EXPECT_FALSE(r.accessed_in_week(0));
    ASSERT_TRUE(r.accessed_in_week(1));
    EXPECT_EQ(r.unaccessed_age(1), MAX_UNACCCESSED_WEEK_AGE - most_recent);
}

TEST_F(Access_record_test, age_this_week)
{
    unsigned most_recent = 1;
    unsigned today = 7;
    r.access(0);
    r.access(most_recent);
    EXPECT_EQ(r.age(today), today - most_recent);
}

TEST_F(Access_record_test, age_last_week_earlier)
{
    unsigned most_recent = 1;
    unsigned today = 2;
    r.access(most_recent);
    r.weekly();
    EXPECT_EQ(r.age(today), today + Test_record_type::DAYS_PER_WEEK - most_recent);
}

TEST_F(Access_record_test, age_last_week_later)
{
    unsigned most_recent = Test_record_type::DAYS_PER_WEEK - 1; // last day of week.
    unsigned today = 1;
    r.access(3);
    r.access(most_recent);
    r.weekly();
    EXPECT_EQ(r.age(today), today + Test_record_type::DAYS_PER_WEEK - most_recent);
}

TEST_F(Access_record_test, age_this_week_vs_last_week)
{
    unsigned most_recent = 3;
    unsigned today = 4;
    r.access(3);
    r.weekly();
    r.access(most_recent);
    EXPECT_EQ(r.age(today), today - most_recent);
 }

TEST_F(Access_record_test, age_no_access)
{
    unsigned today = 1;
    EXPECT_EQ(r.age(today), today + (N_WEEKS - 1) * Test_record_type::DAYS_PER_WEEK);
}

// Verify difference between 2 records: for age_plus we don't care about the value itself.
TEST_F(Access_record_test, age_plus_this_week)
{
    unsigned r_day_of_week = 0;
    r.access(r_day_of_week);
    unsigned r2_day_of_week = 1;
    r2.access(r2_day_of_week);

    EXPECT_EQ(r.age_plus(), r2.age_plus() + (r2_day_of_week - r_day_of_week));
}

// Verify difference between 2 records: for age_plus we don't care about the value itself.
// Both records are from last week.
TEST_F(Access_record_test, age_plus_last_week)
{
    unsigned r_day_of_week = 2;
    r.access(r_day_of_week);
    unsigned r2_day_of_week = 6;
    r2.access(r2_day_of_week);
    r.weekly();
    r2.weekly();

    EXPECT_EQ(r.age_plus(), r2.age_plus() + (r2_day_of_week - r_day_of_week));
}

// Verify difference between 2 records: for age_plus we don't care about the value itself.
// Last day of last week is one day older than first day of this week.
TEST_F(Access_record_test, age_plus_this_week_vs_last_week)
{
    r.access(Test_record_type::DAYS_PER_WEEK - 1);
    r.weekly();
    r2.access(0);

    EXPECT_EQ(r.age_plus(), r2.age_plus() + 1);
}

TEST_F(Access_record_test, no_access)
{
    EXPECT_FALSE(r.accessed_in_week(0));
    EXPECT_FALSE(r.accessed_in_week(1));
}

TEST_F(Access_record_test, select_1_unaccessed)
{
    EXPECT_FALSE(r.accessed_in_week(0));
    EXPECT_FALSE(r.accessed_in_week(1));

    auto k = select_record<Week_type, N_WEEKS>({{44, &r}});
    EXPECT_EQ(k, 44);
    auto ks = select_record_simple<Week_type, N_WEEKS>({{44, &r}});
    EXPECT_EQ(ks, 44);
}

// No records are accessed, select chooses one of them.
TEST_F(Access_record_test, select_2_unaccessed)
{
    EXPECT_FALSE(r.accessed_in_week(0));
    EXPECT_FALSE(r.accessed_in_week(1));
    EXPECT_FALSE(r2.accessed_in_week(0));
    EXPECT_FALSE(r2.accessed_in_week(1));
    auto k = select_record<Week_type, N_WEEKS>({{3, &r}, {4,&r2}});
    EXPECT_EQ(k, 3);
    auto ks = select_record_simple<Week_type, N_WEEKS>({{3, &r}, {4,&r2}});
    EXPECT_EQ(ks, 3);
}

TEST_F(Access_record_test, select_2nd_this_week)
{
    r.access(3);
    r2.access(2); // earlier
    auto k = select_record<Week_type, N_WEEKS>({{11, &r}, {13, &r2}});
    EXPECT_EQ(k, 13);
    auto ks = select_record_simple<Week_type, N_WEEKS>({{11, &r}, {13, &r2}});
    EXPECT_EQ(ks, 13);
}

TEST_F(Access_record_test, select_1st_this_week)
{
    r.access(3); // earlier
    r2.access(4);
    auto k = select_record<Week_type, N_WEEKS>({{33, &r}, {34, &r2}});
    EXPECT_EQ(k, 33);
    auto ks = select_record_simple<Week_type, N_WEEKS>({{33, &r}, {34, &r2}});
    EXPECT_EQ(ks, 33);
}

TEST_F(Access_record_test, select_2nd_last_week)
{
    r.access(7);
    r2.access(0); // earlier
    r.weekly();
    r2.weekly();
    auto k = select_record<Week_type, N_WEEKS>({{33, &r}, {36, &r2}});
    EXPECT_EQ(k, 36);
    auto ks = select_record_simple<Week_type, N_WEEKS>({{33, &r}, {36, &r2}});
    EXPECT_EQ(ks, 36);
}

TEST_F(Access_record_test, select_1st_last_week)
{
    r.access(0); // earlier
    r2.access(1);
    r.weekly();
    r2.weekly();
    auto k = select_record<Week_type, N_WEEKS>({{35, &r}, {33, &r2}});
    EXPECT_EQ(k, 35);
    auto ks = select_record_simple<Week_type, N_WEEKS>({{35, &r}, {33, &r2}});
    EXPECT_EQ(ks, 35);
}

TEST_F(Access_record_test, select_1st_last_week_over_this)
{
    r.access(0);
    r.weekly();
    r2.weekly();
    r2.access(1); // Access this week
    auto k = select_record<Week_type, N_WEEKS>({{30, &r}, {33, &r2}});
    EXPECT_EQ(k, 30);
    auto ks = select_record_simple<Week_type, N_WEEKS>({{30, &r}, {33, &r2}});
    EXPECT_EQ(ks, 30);
}

TEST_F(Access_record_test, select_2nd_last_week_over_this)
{
    r.access(0);
    r.weekly();
    r2.weekly();
    r2.access(1); // Access this week
    auto k = select_record<Week_type, N_WEEKS>({{37, &r2}, {33, &r}});
    EXPECT_EQ(k, 33);
    auto ks = select_record_simple<Week_type, N_WEEKS>({{37, &r2}, {33, &r}});
    EXPECT_EQ(ks, 33);
}

TEST_F(Access_record_test, select_unaccessed_over_this_or_last)
{
    r.access(0);
    r.weekly();
    r2.access(1); // Access this week
    auto k = select_record<Week_type, N_WEEKS>({{77, &r3}, {88, &r2}, {99, &r}});
    EXPECT_EQ(k, 77);
    auto ks = select_record_simple<Week_type, N_WEEKS>({{77, &r3}, {88, &r2}, {99, &r}});
    EXPECT_EQ(ks, 77);
}
