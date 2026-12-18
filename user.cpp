#include "user.h"
using namespace std;

User::User(string name){
    if(name == "") throw "user must have a name";
    else this->name = name;
};

string& User::get_name() {
    return name;
}

vector<Message*>& User::get_inbox() {
    return inbox;
}

void User::send_message() {
    //place_holder
}

void User::receive(Message* message) {
    if(!message) throw "there must be a message to send";
    if(message->get_recipient() != name) throw "incorrect receiver";
    inbox.push_back(message);
}
