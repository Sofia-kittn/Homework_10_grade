#pragma once
#include <string>

using namespace std;

class Message{
    string sender;
    string recipient;
    string text;
public:
    Message(string send_name, string rec_name, string text_f);
    virtual ~Message() = default;

    string& get_sender();
    string& get_recipient();
    string& get_text();

    virtual string type() = 0;
    virtual double cost() = 0;
};