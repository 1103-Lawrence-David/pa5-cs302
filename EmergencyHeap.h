#include "Emergency.h"

#ifndef EMERGENCYHEAP
#define EMERGENCYHEAP
class EmergencyHeap{
    vector<Emergency>heap;
    void heapifyUp(int);
    void heapifyDown(int);

    public:
        EmergencyHeap();
        void insert(const Emergency&);
        Emergency peek() const;
        Emergency removeMax();
        bool empty() const;
        int size() const;
        void display() const;

};
#endif