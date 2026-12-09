#include <iostream>
#include <vector>
using namespace std;
struct Emergency{
    int callID = -1;
    string location = "";
    string description = "";
    int priority = -1;
    
    bool operator>(const Emergency& other) const{
        if(priority != other.priority){
            return priority > other.priority;
        }
        return callID < other.callID;
    }
};
