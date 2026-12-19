#include "payment.h"

using namespace std;

Payment::Payment(string owner, string type, double commission): owner(owner), type(type), commission(commission){};

string Payment::get_owner(){
    return owner;
}
string Payment::get_type(){
    return type;
}
double Payment::get_commission(){
    return commission;
}