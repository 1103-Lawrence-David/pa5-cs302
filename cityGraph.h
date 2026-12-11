#include "Edge.h"
#include "Route.h"
#include "LinkedQueue.h"
#include "LinkedStack.h"
#include "EmergencyHeap.h"

#ifndef CITYGRAPH
#define CITYGRAPH

class cityGraph{
    vector<string> locations;
    vector<vector<Edge>> adjacencyList;

    public:
        int addLocation(const string&);
        void addRoad(int, int, int);
        void display() const;

        int getLocationIndex(const string&) const;
        string getLocationName(int) const;
        int getNumLocations() const;

        vector<int>BFS(int)const;
        vector<int>DFS(int)const;
        bool pathExists(int,int) const;

        Route shortestPath(int, int) const;
        void removeRoad(int, int);

};
#endif
