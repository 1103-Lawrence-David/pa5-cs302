#include "cityGraph.h"
#include <fstream>

void loadFile(cityGraph& city, const string& locationFile, const string& roadFile){
    ifstream loc(locationFile);
    string locationName;

    if(!loc.is_open()){
        cout << "error: could not open locations!" << endl;
        return;
    }
    while(loc >> locationName){
        city.addLocation(locationName);
    }
    loc.close();

    ifstream road(roadFile);
    if(!road.is_open()){
        cout << "error: could not open roads!" << endl;
        return;
    }

    string fromName, toName;
    int time;

    while(road >> fromName >> toName >> time){
        int fromIndex = city.getLocationIndex(fromName);
        int toIndex = city.getLocationIndex(toName);
        if(fromIndex != -1 && toIndex != -1){
            city.addRoad(fromIndex, toIndex, time);
        }
    }
    road.close();
}

void displayRoute(const cityGraph& city, const Route& route, const string& destName){
    if(route.totalTime == -1 || route.path.empty()){
        cout << destName << " is unreachable" << endl;
        return;
    }
    for(int i = 0; i < route.path.size(); i++){
        cout << city.getLocationName(route.path[i]);
        if(i < route.path.size() - 1){
            cout << " ->";
        }
    }
    cout << "Time: " << route.totalTime << " minutes." << endl;
}

void displayMenu(int& choice){
    cout << endl << "-------Emergency Dispatch---------" << endl;
    cout << "1. add emergency" << endl << "2. View highest priority emergency"
    << endl << "3. Dispatch next emergency" << endl << "4.display pending emergency" << endl
    << "5. add location" << endl << "6. add road" << endl << "7. remoce road" << endl
    << "8. display road network" << endl << "9. explore locations" << endl << "10. find fastest route"
    << endl << "0. exit" << endl << "choice: ";
    cin >> choice;
    cout << endl;
}

void choice1(EmergencyHeap& dispatchQueue){
    Emergency e;
    cout << "Enter Call ID: ";
    cin >> e.callID;
    cout << "Enter Location: ";
    cin >> e.location;
    cin.ignore();
    cout << "Enter Description: ";
    getline(cin, e.description);
    cout << "Enter Priority (1-10): ";
    cin >> e.priority;

    dispatchQueue.insert(e);
    cout << "Emergency call " << e.callID << " added." << endl;
}

void choice2(EmergencyHeap& dispatchQueue){
    if(dispatchQueue.empty()){
        cout << "No pending emergencies" << endl;
    }
    else{
        Emergency top = dispatchQueue.peek();
        cout << "Next call " << top.callID << ": " << top.description << " at " <<
        top.location << " (priority " << top.priority << ")" << endl;
    }
}

void choice3(EmergencyHeap& dispatchQueue, cityGraph city){
    if(dispatchQueue.empty()){
        cout << "No emergencies to dispatch" << endl;
    }
    else{
        Emergency nextcall = dispatchQueue.removeMax();
        int stationIndex = city.getLocationIndex("FireStation");
        int targetIndex = city.getLocationIndex(nextcall.location);

        cout << "====================================" << endl
        << "DISPATCHING EMERGENCY" << endl
        << "====================================" << endl
        << "Call: " << nextcall.callID << endl
        << "Emergency: " << nextcall.description << endl
        << "Priority: " << nextcall.priority << endl
        << "Location: " << nextcall.location << endl;
        if(stationIndex == -1 || targetIndex == -1){
            cout << nextcall.location << " Is unreachable" << endl;
        }
        else{
            Route fast = city.shortestPath(stationIndex, targetIndex);
            if(fast.totalTime == -1){
                cout << nextcall.location << " is unreachable" << endl;
            }
            else{
                cout << "Route: " << endl;
                displayRoute(city, fast, nextcall.location);
            }
        }
    }
    cout << "-----------" << endl;
}

void choice4(EmergencyHeap& dispatchQueue){
    if(dispatchQueue.empty()){
        cout << "no emergencies." << endl;
    }
    else{
        dispatchQueue.display();
    }
}

void choice5(cityGraph& city){
    string name;
    cout << "enter new location name: ";
    cin >> name;
    city.addLocation(name);
    cout << name << " added to the network" << endl;
}

void choice6(cityGraph& city){
    string from, to;
    int time;
    cout << "Enter starting location: ";
    cin >> from;
    cout << "Enter destination location: ";
    cin >> to;
    cout << "Enter travel time (minutes): ";
    cin >> time;

    int u = city.getLocationIndex(from);
    int v = city.getLocationIndex(to);
    if(u == -1 || v == -1){
        cout << "One or both locations do not exist." << endl;
    } 
    else{
        city.addRoad(u, v, time);
         cout << "Road added between " << from << " and " << to << "." << endl;
    }
}

void choice7(cityGraph& city){
    string from, to;
    cout << "Enter first location of closed road: ";
    cin >> from;
    cout << "Enter second location of closed road: ";
    cin >> to;

    int u = city.getLocationIndex(from);
    int v = city.getLocationIndex(to);
    if(u == -1 || v == -1){
        cout << "One or both locations do not exist." << endl;
    }
    else{
        city.removeRoad(u, v);
    }
}

void choice9(cityGraph& city){
    string startName;
    cout << "Enter starting location: ";
    cin >> startName;
    int startIndex = city.getLocationIndex(startName);
    if(startIndex == -1){
        cout << "Location not found." << endl;
    }
    else{
        vector<int> bfsOrder = city.BFS(startIndex);
        cout << "Locations reachable (BFS):" << endl;
        for(int i = 0; i < bfsOrder.size(); i++){
            cout << city.getLocationName(bfsOrder[i]) << endl;
        }

        vector<int> dfsOrder = city.DFS(startIndex);
        cout << "Locations reachable (DFS):" << endl;
        for(int i = 0; i < dfsOrder.size(); i++){
            cout << city.getLocationName(dfsOrder[i]) << endl;
        }
    }
}

void choice10(cityGraph& city){
    string from, to;
    cout << "Enter starting location: ";
    cin >> from;
    cout << "Enter destination location: ";
    cin >> to;

    int u = city.getLocationIndex(from);
    int v = city.getLocationIndex(to);
    if(u == -1 || v == -1){
        cout << "One or both locations do not exist." << endl;
    }
    else{
        Route fastest = city.shortestPath(u, v);
        if(fastest.totalTime == -1){
            cout << "WARNING: " << to << " is currently unreachable." << endl;
        }
        else{
            cout << "Fastest route from " << from << " to " << to << ":" << endl;
            displayRoute(city, fastest, to);
        }
    }
}