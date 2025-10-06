#include <iostream>
#include <string>
#include <vector>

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
        
        vector<int>    edges(int vertex) const {
            return this->_edges[vertex];
        }
};

void Graph::readGraph() {
    int edgeCount;
    cin >> _vtxCount;
    
    for (int i = 0; i < _vtxCount; ++i) {
        _edges.push_back(vector<int>());
    } 
    
    for (int from = 0; from < _vtxCount; ++from) {
    	for (int to = 0; to < _vtxCount; ++to) {
        	int eg;
        	cin >> eg;
			if (eg == 1) {
        		_edges[from].push_back(to);
        	}
    	}
    }
}


void dfs(int vtx, int from, const Graph& graph, vector<int>& visited, int time, vector<int>& path) {
    if (visited[vtx] == -1) return;
	if (visited[vtx] > 0) {
    	cout << "cycle len = " << time - visited[vtx] << ", -> " << path.size() << endl;
    	int i = path.size() - 2;
		while (i >= 0 && path[i] != vtx) {
			cout << path[i] << " ";
			i--;
		}
		cout << vtx << endl;
		return;
	}

    visited[vtx] = time;
    for (auto v : graph.edges(vtx)){
    	if (v == from) continue;
    	path.push_back(v);
        dfs(v, vtx, graph, visited, time + 1, path);
        path.pop_back();
    }
    visited[vtx] = -1;
}

int main() {
    Graph gr;
    gr.readGraph();
    
    vector<int> visited(gr.vertexCount(), 0);
	vector<int> path;
	dfs(0, -1, gr, visited, 1, path);	
	return 0;
}
