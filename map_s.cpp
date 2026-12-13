#include "map_s.h"

template<typename k, typename v>
Node<k, v>::Node(k key, v val): val(val), key(key){}

template<typename k, typename v>
SimMap<k, v>::SimMap(): head(nullptr), size(0) {}

template<typename k, typename v>
SimMap<k, v>::~SimMap(){
    clear(head);
    size = 0;
    head = nullptr;
}

template<typename k, typename v>
void SimMap<k, v>::clear(Node<k, v> *n) {
    if(!n) return;
    clear(n->next);
    delete n;
}

template<typename k, typename v>
Node<k, v> *SimMap<k, v>::find(k key) {
    Node<k, v>* cur = head;

    while(cur){
        if(cur->key == key) return cur;
        cur = cur->next;
    }
    return nullptr;
}

template<typename k, typename v>
void SimMap<k, v>::insert(k key, v val) {
    if(size == 0){
        head = new Node<k, v>(key, val);
        size++;
        return;
    }
    if(find(key)) throw "error insert key already exists";

    auto* new_n = new Node<k, v>(key, val);
    new_n->next = head;
    head->prev = new_n;
    head = new_n;
    size++;
}

template<typename k, typename v>
v SimMap<k, v>::get_v(k key) {
    Node<k, v>* cur = find(key);

    if(!cur) throw "error get_v no such key";
    else return cur->val;
}

template<typename k, typename v>
void SimMap<k, v>::del(k key) {
    Node<k, v>* cur = find(key);

    if(!cur) throw "error del no such key";
    else{
        if(cur == head) head = head->next;
        if(cur->next) cur->next->prev = cur->prev;
        if(cur->prev) cur->prev->next = cur->next;
        delete cur;
        size--;
    }
}

template<typename k, typename v>
void SimMap<k, v>::update(k key, v val) {
    Node<k, v>* cur = find(key);

    if(!cur) throw "error update no such key";
    cur->val = val;
}

template<typename k, typename v>
bool SimMap<k, v>::contains(k key) {
    Node<k, v>* cur = find(key);

    return cur != nullptr;
}

template<typename k, typename v>
bool SimMap<k, v>::empty() {
    return size == 0;
}

template<typename k, typename v>
int SimMap<k, v>::what_size() {
    return size;
}
