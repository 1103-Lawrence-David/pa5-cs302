#include "Edge.h"

#ifndef CITYGRAPH
#define CITYGRAPH

class cityGraph{
    vector<string> locations;
    vector<vector<Edge>> adjacencyList;

    public:
        int addLocation(const string&);
        void addRoad(int, int, int);
        void display() const;
        vector<int>BFS(int)const;
        vector<int>DFS(int)const;
        bool pathExists(int,int) const;

};
#endif
