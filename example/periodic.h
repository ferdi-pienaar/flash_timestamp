/*
 */
#pragma once
#include <vector>
#include <thread>
#include <atomic>

struct Client;

class Periodic
{
public:
    Periodic(std::vector<Client> &clients, std::atomic<uint8_t> &dow) : m_clients(clients), m_day_of_week(dow) {}
    void start();

private:
    void thread_entry();
    void daily();
    void weekly();

    std::vector<Client> &m_clients;
    std::thread m_thread;
    std::atomic<uint8_t> &m_day_of_week; // Set by this thread, owned by root.
};
