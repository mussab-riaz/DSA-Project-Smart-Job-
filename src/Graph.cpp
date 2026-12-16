#include "../include/Graph.h"
int CandidateGraph::findGraphIndex(int id) const {
    for (int i = 0; i < vertexCount; i++) {
        if (graphIds[i] == id) {
            return i;
        }
    }
    return -1; 
}
std::vector<int> CandidateGraph::runBFS(int startId) {
    std::vector<int> traversalResult;
    int startIndex = findGraphIndex(startId);
    if (startIndex == -1 || vertexCount == 0) return traversalResult;

    std::vector<bool> visited(vertexCount, false);
    std::vector<int> bfsQueue(vertexCount);
    int front = 0, rear = 0;   
    bfsQueue[rear++] = startIndex;
    visited[startIndex] = true;
    while (front < rear) {
        int current = bfsQueue[front++];
        traversalResult.push_back(graphIds[current]);
        for (int i = 0; i < vertexCount; i++) {
            if (graph[current][i] == 1 && !visited[i]) {
                visited[i] = true;
                bfsQueue[rear++] = i;
            }
        }
    }
    return traversalResult; 
}
void CandidateGraph::dfsHelper(int current, std::vector<bool>& visited, std::vector<int>& traversalResult) const {
    visited[current] = true;
    traversalResult.push_back(graphIds[current]);
    for (int i = 0; i < vertexCount; i++) {
        if (graph[current][i] == 1 && !visited[i]) {
            dfsHelper(i, visited, traversalResult);
        }
    }
}
std::vector<int> CandidateGraph::runDFS(int startId) {
    std::vector<int> traversalResult;
    int startIndex = findGraphIndex(startId);
    if (startIndex == -1 || vertexCount == 0) return traversalResult;

    std::vector<bool> visited(vertexCount, false);
    dfsHelper(startIndex, visited, traversalResult);
    
    return traversalResult; 
}
std::vector<int> CandidateGraph::getConnectedEdges(int candidateId) const {
    std::vector<int> edges;
    int index = findGraphIndex(candidateId);
    if (index == -1) return edges;

    for (int i = 0; i < vertexCount; i++) {
        if (graph[index][i] == 1) {
            edges.push_back(graphIds[i]);
        }
    }
    return edges; 
}