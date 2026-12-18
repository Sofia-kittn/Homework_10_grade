#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "message.h"
#include "user.h"
#include <string>

using namespace std;

class TestMessage : public Message{
public:
    TestMessage(string sender, string recipient, string text): Message(sender, recipient, text){}

    string type() override{
        return "test";
    }

    double cost() override{
        return 0.0;
    }
};

TEST_CASE("check Message build") {
    TestMessage message("Petya", "Vasya", "Hello");

    CHECK_EQ(message.get_sender(), string("Petya"));
    CHECK_EQ(message.get_recipient(), string("Vasya"));
    CHECK_EQ(message.get_text(), string("Hello"));
    CHECK_EQ(message.type(), string("test"));
    CHECK_EQ(message.cost(), 0.0);

    Message& base_message = message;
    CHECK_EQ(base_message.type(), string("test"));
    CHECK_EQ(base_message.cost(), 0.0);
}

TEST_CASE("check empty data") {
    bool caught_sender = false;
    try{
        TestMessage message("", "Vasya", "Hello");
    } catch(const char*){
        caught_sender = true;
    }
    CHECK(caught_sender);

    bool caught_user = false;
    try{
        TestMessage message("Petya", "", "Hello");
    } catch(const char*){
        caught_user = true;
    }
    CHECK(caught_user);
}

TEST_CASE("check User fields") {
    User user("Petya");

    CHECK_EQ(user.get_name(), string("Petya"));
    CHECK(user.get_inbox().empty());

    bool caught_name = false;
    try{
        User invalid_user("");
    } catch(const char*){
        caught_name = true;
    }
    CHECK(caught_name);
}

TEST_CASE("check User receive message") {
    User user("Vasya");
    TestMessage message("Petya", "Vasya", "Hello");
    user.receive(&message);

    REQUIRE_EQ(user.get_inbox().size(), 1);
    CHECK_EQ(user.get_inbox()[0], &message);
    CHECK_EQ(user.get_inbox()[0]->get_sender(), string("Petya"));
    CHECK_EQ(user.get_inbox()[0]->get_recipient(), string("Vasya"));
    CHECK_EQ(user.get_inbox()[0]->get_text(), string("Hello"));
    
    bool caught_null = false;
    try{
        user.receive(nullptr);
    } catch(const char*){
        caught_null = true;
    }
    CHECK(caught_null);
    CHECK_EQ(user.get_inbox().size(), 1);

    TestMessage message2("Petya", "Eve", "Hello");
    bool caught_wrong_user = false;
    try{
        user.receive(&message2);
    } catch(const char*){
        caught_wrong_user = true;
    }
    CHECK(caught_wrong_user);
    CHECK_EQ(user.get_inbox().size(), 1);
}