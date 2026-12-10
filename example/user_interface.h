/*
 */
#pragma once
#include <vector>
#include <map>
#include "client.h"
#include <atomic>

class User_interface
{
public:
    User_interface(std::vector<Client> &clients, const std::atomic<uint8_t> &dow);
    void run();

private:
    bool handle_command();
    void handle_access(unsigned id);
    void dump_status();

    std::vector<Client> &m_clients;
    const std::atomic<uint8_t> &m_day_of_week; // counter owned by root, set by weekly.
    std::map<unsigned, Example_record_type *> m_client_map;

};
