#include <iostream>
#include <algorithm>
#include "map_s.h"
#include <vector>
#include <string>

using namespace std;

int main() {
    string s;
    SimMap<string, int> sm;
    vector<string> uniq;

    while(cin >> s){
        if(sm.contains(s)){
            sm.update(s, sm.get_v(s) + 1);
        }else{
            uniq.push_back(s);
            sm.insert(s, 1);
        }
    }

    for(string& cur : uniq){
        cout << cur << " in text counted " << sm.get_v(cur) << " times\n";
    }
}