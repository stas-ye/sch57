#include <iostream>
#include <vector>
#include <map>

using namespace std;

class Graph {
    private:
        int _vtxCount = 0;
        vector<vector<int>> _edges;
    public:
        void readGraph();
        
        int vertexCount() {
            return _vtxCount;
        } 
        
        vector<int> edges(int vertex) const {
            return this->_edges[vertex];
        }
};

void Graph::readGraph() {
    cin >> _vtxCount;
    int edgeCount = _vtxCount - 1;
    
    for (int i = 0; i < _vtxCount; ++i) {
        _edges.push_back(vector<int>());
    } 
    
    for (int i = 0; i < edgeCount; ++i) {
        int from, to;
        cin >> from >> to; 
        _edges[from - 1].push_back(to - 1);
        _edges[to - 1].push_back(from - 1);
    }
}


void dfs(int vtx, const Graph& graph, vector<int>& visited, int time) {
    if (visited[vtx]) return;

    visited[vtx] = time;
    for (auto v : graph.edges(vtx)){
        dfs(v, graph, visited, time + 1);
    }
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
        
    Graph gr;
    gr.readGraph();
    
    vector<int> visited(gr.vertexCount(), 0);

    dfs(0, gr, visited, 1);
    int mostDistant = 0;
    int maxDistance = 0;
    for (int i = 0; i < visited.size(); ++i) {
        if (visited[i] > maxDistance) {
            maxDistance = visited[i];
            mostDistant = i;
        }
    }
    for (int i = 0; i < visited.size(); ++i) {
        visited[i] = 0;
    }
    
    dfs(mostDistant, gr, visited, 1);
    
    maxDistance = 0;
    for (int i = 0; i < visited.size(); ++i) {
        if (visited[i] > maxDistance) {
            maxDistance = visited[i];
        }
    }
    
    cout << maxDistance - 1 << endl;
    return 0;
}
