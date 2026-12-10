/*
  Manual test framework that accepts inputs from stdin.

 */
#include "client.h"
#include "user_interface.h"
#include "periodic.h"
#include <vector>
#include <atomic>

using namespace std;
using namespace Access_record;

int main(int argc, char **argv)
{
    std::vector<Client> clients = {Client(), Client(), Client()};

    // This is set by weekly, read by the other thread.
    std::atomic<uint8_t> day_of_week = 0;

    Periodic periodic(clients, day_of_week);
    periodic.start();
    User_interface user_interface(clients, day_of_week);
    user_interface.run();
    return 0;
}
