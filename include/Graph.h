#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>

class CandidateGraph {
private:
    static const int MAX_VERTICES = 100;
    int graphIds[MAX_VERTICES];
    int graph[MAX_VERTICES][MAX_VERTICES];
    int vertexCount;

    int findGraphIndex(int candidateId) const;
    void dfsHelper(int current, std::vector<bool>& visited, std::vector<int>& traversalResult) const;

public:
    CandidateGraph();

    bool addVertex(int candidateId);
    bool addEdge(int firstId, int secondId);
    
    
    std::vector<int> runBFS(int startId);
    std::vector<int> runDFS(int startId);
    
    
    std::vector<int> getConnectedEdges(int candidateId) const;
};

#endif