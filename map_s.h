#pragma once

template<typename k, typename v>
struct Node{
    k key;
    v val;
    Node* next = nullptr;
    Node* prev = nullptr;

    Node(k key, v val);
};

template<typename k, typename v>
class SimMap{
    Node<k, v>* head;
    int size;

    // очистка всей мапы
    void clear(Node<k, v>* n);

    // поиск узла по ключу
    Node<k, v>* find(k key);

public:
    SimMap();
    ~SimMap();

    // добавление пары (ключ, значение)
    void insert(k key, v val);

    // получение значения по ключу
    v get_v(k key);

    // удаление по ключу
    void del(k key);

    // изменение значения по ключу
    void update(k key, v val);

    // проверка наличия ключа
    bool contains(k key);

    // проверка пустоты
    bool empty();

    // размер мапы
    int what_size();
};

