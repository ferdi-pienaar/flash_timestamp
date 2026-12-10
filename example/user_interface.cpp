/*
 * This is the client's command-line interface to a human operator.
 */
#include "user_interface.h"
#include <iostream>
#include <sstream>
#include "client.h"
#include "select_record.h"
#include <bitset>

using namespace std;
using namespace Access_record;

User_interface::User_interface(std::vector<Client> &clients, const std::atomic<uint8_t> &dow)
    : m_clients(clients), m_day_of_week(dow)
{
    for (unsigned k = 0; k < m_clients.size(); ++k)
    {
        // We pass m_client_map to the select fn: the client's key is its index in m_clients.
        // It means we can use the output from select to index m_clients.
        m_client_map.insert({k, &(m_clients[k].access)});
    }
}

// Note: this fn never returns.
void User_interface::run()
{
    while (true)
    {
        handle_command();
    }
}

// Read line from stdin and ...
bool User_interface::handle_command()
{
    string input;
    getline(std::cin, input);
    istringstream line(input);
    unsigned id;
    line >> id;
    handle_access(id);
    dump_status();
    return true;
}

// If a client already has the id, refresh its access.
// If no client has this id, we evict the oldest, claim its slot by changing the id, and mark the access.
void User_interface::handle_access(unsigned id)
{
    for (auto &cl : m_clients)
    {
        if (id == cl.id)
        {
            cl.access.access(m_day_of_week);
            cout << "refresh id " << id << endl;
            return;
        }
    }
    // No client has the id, so evict the selected (oldest-access) one.
    auto evict = select_record<Week_type>(m_client_map);
    auto &cl = m_clients[evict];
    cout << "new id " << id << ": evict " << cl.id << " at " << evict << " age " << cl.access.age(m_day_of_week) << endl;
    cl.id = id;
    cl.access.access(m_day_of_week);
}

void User_interface::dump_status()
{
    cout << "DAY " << (unsigned)m_day_of_week << ".  ";
    for (auto &cl : m_clients)
    {
        cout << cl.id << " age " << cl.access.age(m_day_of_week) << ".  ";
    }
    cout << endl;

    // Print 'today' marker 'v' above the record bitmaps.
    unsigned l = Example_record_type::DAYS_PER_WEEK - m_day_of_week - 1;
    for (unsigned i = 0; i < l; i++)
    {
        cout << " ";
    }
    cout << "v" << endl;
    for (auto &cl : m_clients)
    {
        auto record = cl.access.get_record();
        for (unsigned w = 0; w < record.size(); ++w)
        {
            cout << std::bitset<CHAR_BIT * sizeof(Week_type)>(record[w]) << " ";
        }
        cout << endl;
    }
}
