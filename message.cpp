#include "message.h"

using namespace std;

Message::Message(string send_name, string rec_name, string text_f): text(text_f) {
    if(send_name == "") throw "message must have a sender";
    sender = send_name;
    if(rec_name == "") throw "message must have a recipient";
    recipient = rec_name;
}

string& Message::get_sender() {
    return sender;
}

string& Message::get_recipient() {
    return recipient;
}

string& Message::get_text() {
    return text;
}


