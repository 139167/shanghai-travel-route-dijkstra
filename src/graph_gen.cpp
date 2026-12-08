#include <cstdlib>
#include <ctime>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

vector<vector<pair<int, int>>> generate_random_graph(int num_vertices, int num_edges) {
    vector<vector<pair<int, int>>> graph(num_vertices);
    
    for (int i = 0; i < num_edges; i++) {
        int source = rand() % num_vertices;
        int target = rand() % num_vertices;
        int weight = rand() % 10 + 1;
        
        graph[source].push_back(make_pair(target, weight));
    }
    
    return graph;
}

int main(void) {
    srand(time(0));
    
    int num_vertices;
    int num_edges;

    cout << "Input Vertices Number = " << endl;
    cin >> num_vertices;
    cout << "Input Edges Number = " << endl;
    cin >> num_edges;
    
    vector<vector<pair<int, int>>> graph = generate_random_graph(num_vertices, num_edges);
    
    cout << "Randomly generated graph with " << num_vertices << " vertices and " << num_edges << " edges:" << endl;
    
    for (int i = 0; i < num_vertices; i++) {
        cout << "Vertex " << i << ": ";
        
        for (const auto& edge : graph[i])
            cout << "(" << edge.first << ", " << edge.second << ") ";
        
        cout << endl;
    }
    
    return 0;
}
