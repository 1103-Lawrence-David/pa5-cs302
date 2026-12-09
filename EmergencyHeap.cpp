#include "EmergencyHeap.h"

void EmergencyHeap::heapifyUp(int index){
    while(index > 0){
        int parent = (index-1)/2;
        if(heap[index] > heap[parent]){
            swap(heap[index],heap[parent]);
            index = parent;
        }
        else{
            break;
        }
    }
}

void EmergencyHeap::heapifyDown(int index){
    int n = heap.size();
    while(true){
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int highest = index;
        
        if(left < n && heap[left] > heap[highest]){
            highest = left;
        }

        if(right < n && heap[right] > heap[highest]){
            highest = right;
        }

        if(highest != index){
            swap(heap[index], heap[highest]);
            index = highest;
        }
        else{
            break;
        }
    }
}

void EmergencyHeap::insert(const Emergency& emerge){
    heap.push_back(emerge);
    heapifyUp(heap.size()-1);
}

Emergency EmergencyHeap::peek() const{
    if(empty()){
        return Emergency();
    }
    return heap[0];
}

Emergency EmergencyHeap::removeMax(){
    if(empty()){
        return Emergency();
    }

    Emergency top = heap[0];
    heap[0] = heap.back();
    heap.pop_back();

    if(!empty()){
        heapifyDown(0);
    }
    return top;
}   

bool EmergencyHeap::empty() const{
    return heap.empty();
}

int EmergencyHeap::size() const{
    return heap.size();
}

void EmergencyHeap::display() const{
    cout << "current calls:" << endl;
    for(int i = 0; i < heap.size() - 1; i++){
        cout << "Call " << heap[i].callID << ": " << heap[i].description
        << "at " << heap[i].location << "     Priority " << heap[i].priority << endl;
    }
}