#pragma once

struct Node{
    int val, pr;
    Node* left = nullptr;
    Node* right = nullptr;
    Node* parent = nullptr;

    Node(int v, int p);
    Node();
};

void swap(Node* a, Node* b);

class PriorityQueue{
    Node* root = nullptr;
    Node* last = nullptr;
    int size = 0;

    //поиск узла по позиции
    Node* find(int pos);

    //очищение кучи
    void clear(Node*);

    //слияние очередей
    void merge_n(Node* n);
public:
    PriorityQueue();
    ~PriorityQueue();

    //добавление элемента
    void insert(int val, int p);

    //извлечение max/min элемента
    int del_m();

    //удаление max/min элемента
    void remove_m();

    //взятие max/min элемента
    int get_m();

    // взятие максимального приоритета
    int get_m_pri();

    //проверка пустоты
    bool empty();

    //проверка размера кучи
    int what_size();

    //слияние очередей
    void merge(PriorityQueue* pq);
};