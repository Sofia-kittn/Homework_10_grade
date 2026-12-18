#pragma once
#include <string>
#include <vector>
#include "message.h"

using namespace std;

class User{
    string name;
    vector<Message*> inbox;
public:
    User(string name);

    string& get_name();
    vector<Message*>& get_inbox();

    void send_message();
    void receive(Message* message);
};