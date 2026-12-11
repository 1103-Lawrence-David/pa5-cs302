 #include "cityGraph.h"

int cityGraph::addLocation(const string& name){
    int existing = getLocationIndex(name);
    if (existing != -1){
        return existing;
    }
    locations.push_back(name);
    adjacencyList.push_back(vector<Edge>());
    return locations.size()-1;
}

void cityGraph::addRoad(int from, int to, int travelTime){
    int n = locations.size();
    if(from < 0 || from >= n || to < 0 || to >= n || travelTime < 0){
        cout << " Error in add road!" << endl;
        return;
    }

    adjacencyList[from].push_back({to, travelTime});
    adjacencyList[to].push_back({from, travelTime});
}

void cityGraph::display() const{
    cout << " ---- City Network -----" << endl;
    for(int i = 0; i < locations.size(); i++){
        cout << locations[i] << " ->";
        if(adjacencyList[i].empty()){
            cout << "no connections";
        }
        else{
            for(int j = 0; j< adjacencyList[i].size(); j++){
                int dest = adjacencyList[i][j].destination;
                int weight = adjacencyList[i][j].weight;
                cout << locations[dest] << " (" << weight << " min)";
                if(j < adjacencyList[i].size() -1){
                    cout << ", ";
                }
            }
        }
        cout << endl;
    }
}

int cityGraph::getLocationIndex(const string& name) const{
    for(int i = 0; i < locations.size(); i++){
        if(locations[i] == name){
            return i;
        }
    }
    return -1;
}

string cityGraph::getLocationName(int index) const{
    if(index >= 0 && index < locations.size()){
        return locations[index];
    }
    return "";
}

int cityGraph::getNumLocations() const {
    return locations.size();
}

vector<int>cityGraph::BFS(int start)const{
    vector<int> visitedOrder;
    int n = locations.size();
    
    if(start < 0 || start >= n){
        return visitedOrder;
    }

    vector<bool> visited(n,false);
    LinkedQueue<int> q;

    visited[start] = true;
    q.enqueue(start);

    while(!q.isEmpty()){
        int curr = q.dequeue();
        visitedOrder.push_back(curr);

        for(int i = 0; i < adjacencyList[curr].size(); i++){
            int neighbor = adjacencyList[curr][i].destination;
            if(!visited[neighbor]){
                visited[neighbor] = true;
                q.enqueue(neighbor);
           }
        }
    }
    return visitedOrder;
}

vector<int>cityGraph::DFS(int start)const{
    vector<int> visitedOrder;
    int n = locations.size();
    
    if(start < 0 || start >= n){
        return visitedOrder;
    }

    vector<bool> visited(n,false);
    LinkedStack<int> s;
    s.push(start);

    while(!s.isEmpty()){
        int curr = s.pop();

        if(!visited[curr]){
            visited[curr] = true;
            visitedOrder.push_back(curr);
            
            for(int i = adjacencyList[curr].size() - 1; i>=0; i--){
                int neighbor = adjacencyList[curr][i].destination;
                if(!visited[neighbor]){
                    s.push(neighbor);
                }
            }
        }
    }
    return visitedOrder;
}

bool cityGraph::pathExists(int start, int dest) const{
    int n = locations.size();
    if(start < 0 || start >= n || dest < 0 || dest >= n){
        return false;
    }
    if(start == dest){
        return true;
    }

    vector<int> exists = BFS(start);
    for (int i = 0; i < exists.size(); i++){
        if(exists[i] == dest){
            return true;
        }
    }
    return false;
}

Route cityGraph::shortestPath(int start, int dest) const{
    Route result;
    int n = locations.size();
    if(start < 0 || start >= n || dest < 0 || dest >= n){
        return result;
    }

    vector<int> dist(n, -1);
    vector<int> parent(n,-1);
    EmergencyHeap pq;

    dist[start] = 0;
    Emergency startNode;
    startNode.callID = start;
    startNode.priority = 0;
    pq.insert(startNode);

    while(!pq.empty()){
        Emergency top = pq.removeMax();
        int u = top.callID;
        int currentDist = -top.priority;
        if(dist[u] != -1 && currentDist > dist[u]){
            continue;
        }
        if(u == dest){
            break;
        }

        for(int i = 0; i < adjacencyList[u].size(); i++){
            int v = adjacencyList[u][i].destination;
            int weight = adjacencyList[u][i].weight;
            int newDist = dist[u]  + weight;

            if(dist[v] == -1 || newDist < dist[v]){
                dist[v] = newDist;
                parent[v] = u;

                Emergency nextNode; 
                nextNode.callID = v;
                nextNode.priority = -newDist;
                pq.insert(nextNode);
            }
        }
    }

    if(dist[dest] == -1){
        return result;
    }

    result.totalTime = dist[dest];
    for(int curr = dest; curr != -1; curr = parent[curr]){
        result.path.push_back(curr);
    }

    for(int i = 0, j = result.path.size() - 1; i < j; i++, j--){
        swap(result.path[i], result.path[j]);
    }
    return result;
}

void cityGraph::removeRoad(int from, int to){
    int n = locations.size();
    if(from < 0 || from >= n || to <0 || to >= n){
        cout << "Error in remove road!" << endl;
        return;
    }

    bool removed = false;

    for(int i = 0; i < adjacencyList[from].size(); i++){
        if(adjacencyList[from][i].destination == to){
            adjacencyList[from].erase(adjacencyList[from].begin() + i);
            removed = true;
            break;
        }
    }

    for(int i = 0; i < adjacencyList[to].size(); i++){
        if(adjacencyList[to][i].destination == from){
            adjacencyList[to].erase(adjacencyList[to].begin() + i);
            break;
        }
    }

    if(removed){
        cout << "ROAD CLOASED: " << endl << locations[from] << " <-> " << locations[to] << endl;
    }
    else{
        cout << "No direct road exists between " << locations[from] << "and " << locations[to] << "." << endl;
    }
}