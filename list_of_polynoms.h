#ifndef LIST_OF_POLYNOMS_H
#define LIST_OF_POLYNOMS_H

#include "polynom.h"

struct node {
    polynom data;
    node* next = nullptr;
    int index;
    node(polynom d, int id): data(d), index(id), next(nullptr) {}
};

int size_of_list = 0;
node* start_node = nullptr;

void sort_list() {
    if (start_node == nullptr)
        return;
    node* p = start_node;
    while (p != nullptr) {
        node* q = start_node->next;
        node* prev = start_node;
        while (q != nullptr) {
            if (prev > q) {
                polynom tmp = prev->data;
                prev->data = q->data;
                q->data = tmp;
            }
            q = q->next;
            prev = prev->next;
        }
        p = p->next;
    }
}

void add(const polynom &new_polynom) {
    if (start_node == nullptr) {
        start_node = new node(new_polynom, 1);
        size_of_list = 1;
        return;
    }

    node* p = start_node;
    while (p->next != nullptr) {
        p = p->next;
    }

    p->next = new node(new_polynom, p->index + 1);
    size_of_list++;
}

void del(int ind) {
    if (ind == 1) {
        node* tmp = start_node;
        start_node = start_node->next;
        size_of_list--;
        delete tmp;
        return;
    }
    node* p = start_node;
    while (p->next->index != ind) {
        p = p->next;
    }
    node* tmp = p->next;
    p->next = p->next->next;
    delete tmp;
    size_of_list--;
}

#endif // LIST_OF_POLYNOMS_H
