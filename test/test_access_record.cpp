/*
 */
#include <iostream>
#include "access_record.h"
#include "select_record.h"
#include "gtest/gtest.h"
#include <stdint.h>

using namespace Access_record;

class Access_record_test : public testing::Test
{
protected:
    static constexpr unsigned N_WEEKS = 2;
    Record<uint8_t, N_WEEKS> r;
    Record<uint8_t, N_WEEKS> r2;
    unsigned WEEK = CHAR_BIT * sizeof(uint8_t);
    unsigned MAX_UNACCCESSED_WEEK_AGE = CHAR_BIT * sizeof(unsigned) - 1;
};

TEST_F(Access_record_test, age_this_week)
{
    unsigned most_recent = 1;
    //unsigned today = 6;
    r.access(0);
    r.access(most_recent);
    ASSERT_TRUE(r.accessed_in_week(0));
    EXPECT_EQ(r.unaccessed_age(0), MAX_UNACCCESSED_WEEK_AGE - most_recent);
    EXPECT_FALSE(r.accessed_in_week(1));
    //EXPECT_EQ(r.age(today), today - most_recent);
}

TEST_F(Access_record_test, age_last_week_earlier)
{
    unsigned most_recent = 1;
    //unsigned today = 2;
    r.access(most_recent);
    r.weekly();
    EXPECT_FALSE(r.accessed_in_week(0));
    EXPECT_TRUE(r.accessed_in_week(1));
    EXPECT_EQ(r.unaccessed_age(1), MAX_UNACCCESSED_WEEK_AGE - most_recent);
    //EXPECT_EQ(r.age(today), today + WEEK - most_recent);
}

TEST_F(Access_record_test, age_last_week_later)
{
    unsigned most_recent = r.DAYS_PER_WEEK - 1; // last day of week.
    //unsigned today = 1;
    r.access(3);
    r.access(most_recent);
    r.weekly();
    EXPECT_FALSE(r.accessed_in_week(0));
    ASSERT_TRUE(r.accessed_in_week(1));
    EXPECT_EQ(r.unaccessed_age(1), MAX_UNACCCESSED_WEEK_AGE - most_recent);
    //EXPECT_EQ(r.age(today), today + WEEK - most_recent);
}

TEST_F(Access_record_test, no_access)
{
    EXPECT_FALSE(r.accessed_in_week(0));
    EXPECT_FALSE(r.accessed_in_week(1));
}

TEST_F(Access_record_test, select_none)
{
    Record<uint8_t, N_WEEKS> *old_r = select_record<uint8_t, N_WEEKS>({});
    EXPECT_EQ(old_r, nullptr);
}

TEST_F(Access_record_test, select_1_unaccessed)
{
    EXPECT_FALSE(r.accessed_in_week(0));
    EXPECT_FALSE(r.accessed_in_week(1));
    Record<uint8_t, N_WEEKS> *old_r = select_record<uint8_t, N_WEEKS>({&r});
    EXPECT_EQ(old_r, &r);
}

TEST_F(Access_record_test, select_2nd_this_week)
{
    r.access(3);
    r2.access(2); // earlier
    Record<uint8_t, N_WEEKS> *old_r = select_record<uint8_t, N_WEEKS>({&r, &r2});
    EXPECT_EQ(old_r, &r2);
}

TEST_F(Access_record_test, select_1st_this_week)
{
    r.access(3); // earlier
    r2.access(4);
    Record<uint8_t, N_WEEKS> *old_r = select_record<uint8_t, N_WEEKS>({&r, &r2});
    EXPECT_EQ(old_r, &r);
}

TEST_F(Access_record_test, select_2nd_last_week)
{
    r.access(7);
    r2.access(0); // earlier
    r.weekly();
    r2.weekly();
    Record<uint8_t, N_WEEKS> *old_r = select_record<uint8_t, N_WEEKS>({&r, &r2});
    EXPECT_EQ(old_r, &r2);
}

TEST_F(Access_record_test, select_1st_last_week)
{
    r.access(0); // earlier
    r2.access(1);
    r.weekly();
    r2.weekly();
    Record<uint8_t, N_WEEKS> *old_r = select_record<uint8_t, N_WEEKS>({&r, &r2});
    EXPECT_EQ(old_r, &r);
}

TEST_F(Access_record_test, select_last_week)
{
    r.access(0);
    r.weekly();
    r2.weekly();
    r2.access(1); // Access this week
    Record<uint8_t, N_WEEKS> *old_r = select_record<uint8_t, N_WEEKS>({&r, &r2});
    EXPECT_EQ(old_r, &r);
}
