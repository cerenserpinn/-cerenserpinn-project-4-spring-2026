#ifndef STUDENT_GRAPH
#define STUDENT_GRAPH

#include "binary_heap.h"

#include <fstream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

class Graph {
  
public: 
// one edge in the graoh
    struct Edge{
        int to;  // destination vertex
        double weight; // edge weight
    };

    struct HeapNode{
        int vertex; 
        double distance; 

        bool operator <(const HeapNode &rhs) const{
            return distance < rhs.distance;
        }
    };

    Graph(): vertex_count_(0) {}

    // reads graph from file
    bool readFromFile(const string &filename) {
        ifstream input(filename);

        if (!input) {
            return false;
        }

        // total vertices
        input >> vertex_count_;
        adjacency_.clear();
        adjacency_.resize(vertex_count_ + 1);

        string line; 
        getline(input, line);

        while (getline(input, line)){
            if (line.size() == 0){
                continue;
            }

            stringstream ss(line);
            int from; 
            ss >> from; 

            int to;
            double weight; 

            while (ss >> to >> weight){
                if (from >= 1 && from <= vertex_count_){
                    // add edge into adjacency list
                    adjacency_[from].push_back({to, weight});
                }
            }
        }
        return true;
    }


    // total number of vertices
    int vertextCount() const{
        return vertex_count_;
    }
    // check if two vertices are adjacent 
    bool isAdjacent(int from, int to, double &weight) const{
        if (from < 1 || from > vertex_count_){
            return false;
        }

        for (const Edge &edge : adjacency_[from]){
            if (edge.to == to){
                weight = edge.weight;
                return true;
            }
        }
        return false;
    }

    // shortest path algorithm 
    void dijkstra(int start, vector <double> &dist, vector<int> &previous) const{
        // infinity value
        const double INF = numeric_limits<double>::infinity();
        
        // initialize distances
        dist.assign(vertex_count_ + 1, INF);

        // initialize previous array
        previous.assign(vertex_count_ + 1, -1);

        // keep track of visited vertices
        vector<bool> known(vertex_count_ + 1, false);

        // priority queue
        BinaryHeap<HeapNode> heap;

        dist[start] = 0.0;
        // insert into heap
        heap.insert({start, 0.0});

        while (!heap.isEmpty()){
            HeapNode current; 
            // get smallest distance node
            heap.deleteMin(current);

            int v = current.vertex;

            if (known[v]){
                continue;
            }
            known[v] = true; 

            // check all neighbors
            for (const Edge &edge : adjacency_[v]){
                int w = edge.to;
                double new_dist = dist[v] + edge.weight;

                if (new_dist < dist[w]){
                    dist[w] = new_dist;
                    previous[w] = v;
                    heap.insert({w, new_dist});
                }
            }
        }
    }

    // rebuilds shortest path using previous array
    vector<int> buildPath(int start, int target, const vector<int> &previous) const{
        vector<int> path; 

        // move backwards from target to start
        for (int current = target; current != -1; current = previous[current]){
            path.push_back(current);

            if (current == start){
                break;
            }
        }
        // rever path manually 
        for (int i = 0; i < static_cast<int>(path.size()) / 2; ++i){
            int j = static_cast<int>(path.size()) - 1 - i;
            int temp = path[i];
            path[i] = path[j];
            path[j] = temp;
        }
        return path;
    }

private: 
    int vertex_count_;
    vector<vector<Edge>> adjacency_;

};

// This file is for your graph implementation.
// Add everything you need in between the "ifndef and "endif" statements.
// Do not put anything outside those statements



#endif
