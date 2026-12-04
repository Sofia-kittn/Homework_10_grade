#include "pri.h"
#include <iostream>

using namespace std;

Node::Node(int v, int p): val(v), pr(p){}
Node::Node(): val(0), pr(0){}

void swap(Node* a, Node* b){
    swap(a->val, b->val);
    swap(a->pr, b->pr);
}

PriorityQueue::PriorityQueue(): size(0){}
PriorityQueue::~PriorityQueue(){
    clear(root);
}

Node* PriorityQueue::find(int pos){
    if(pos < 1 || pos > size){
        throw "error find";
    }

    if(pos == 1) return root;

    long long bit = 1;
    while(bit * 2 <= pos / 2){
        bit *= 2;
    }

    Node* cur = root;
    while(bit > 0){
        if(bit & pos) cur = cur->right;
        else cur = cur->left;
        bit /= 2;
    }
    return cur;
}

void PriorityQueue::insert(int val, int p){
    Node* n = new Node(val, p);

    if(root == nullptr){
        root = n;
        last = root;
        size++;
        return;
    }

    int pos = size + 1;
    Node* prev = find(pos / 2);
    n->parent = prev;
    if(pos % 2 == 0) prev->left = n;
    else prev->right = n;
    size++;
    last = n;

    while(n->parent && n->parent->pr < n->pr){
        swap(n, n->parent);
        n = n->parent;
    }
}

int PriorityQueue::del_m(){
    if(!root){
        throw "error del_m PriorityQueue is empty";
    }
    int ans = root->val;

    if(size == 1){
        delete root;
        root = nullptr;
        last = nullptr;
        size = 0;
        return ans;
    }
    size--;

    swap(root, last);
    Node* last_prev = last->parent;
    if(last_prev->left == last) last_prev->left = nullptr;
    else last_prev->right = nullptr;
    Node* del = last;
    last = find(size);
    delete del;

    Node* cur = root;
    while(cur->left != nullptr){
        Node* child = cur->left;
        if(cur->right != nullptr && cur->right->pr > cur->left->pr) child = cur->right;
        if(cur->pr >= child->pr) break;

        swap(cur, child);
        cur = child;
    }

    return ans;
}

void PriorityQueue::remove_m() {
    if(!root){
        throw "error remove_m PriorityQueue is empty";
    }
    if(size == 1){
        delete root;
        root = nullptr;
        last = nullptr;
        size = 0;
        return;
    }
    size--;

    swap(root, last);
    Node* last_prev = last->parent;
    if(last_prev->left == last) last_prev->left = nullptr;
    else last_prev->right = nullptr;
    Node* del = last;
    last = find(size);
    delete del;

    Node* cur = root;
    while(cur->left != nullptr){
        Node* child = cur->left;
        if(cur->right != nullptr && cur->right->pr > cur->left->pr) child = cur->right;
        if(cur->pr >= child->pr) break;

        swap(cur, child);
        cur = child;
    }
}

bool PriorityQueue::empty(){
    return size == 0;
}

int PriorityQueue::get_m(){
    if(!root){
        throw "error get_m PriorityQueue is empty";
    }
    return root->val;
}

int PriorityQueue::get_m_pri(){
    if(!root){
        throw "error get_m_pri PriorityQueue is empty";
    }
    return root->pr;
}

int PriorityQueue::what_size() {
    return size;
}

void PriorityQueue::clear(Node* n) {
    if(!n)return;
    clear(n->right);
    clear(n->left);
    delete n;
}

void PriorityQueue::merge(PriorityQueue *pq){
    merge_n(pq->root);
}

void PriorityQueue::merge_n(Node *n){
    if(!n) return;
    insert(n->val, n->pr);
    merge_n(n->right);
    merge_n(n->left);
}
