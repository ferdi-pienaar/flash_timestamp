#pragma once
#include <cinttypes>
#include "access_record.h"
using Week_type = uint8_t;
using Example_record_type = Access_record::Record<Week_type>;

struct Client
{
    unsigned id;
    Example_record_type access;
};
