#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

#include "graph.h"

using namespace std;

// driver test function for Q1
int graphTestDriver(int argc, char **argv) {
    
    // Begin your code here. Feel free to add any helper functions or classes you need,
    // as long as we only have to call this function to run the specified assignment.

    string graph_file = argv[1];
    string query_file = argv[2];

    Graph graph;
    graph.readFromFile(graph_file);

    ifstream queries(query_file);

    int from; 
    int to;

    while (queries >> from >> to){
        double weight = 0.0;
        cout << from << " " << to << ": ";

        if (graph.isAdjacent(from, to, weight)){
            cout << "connected " << fixed << setprecision(1) << weight << endl;

        } else {
            cout << "not_connected" << endl;
        }
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc != 3) {
		cout << "Usage: " << argv[0] << " <GRAPH_File>" << "<ADJACENCY_QUERYFILE>" << endl;
		return 0;
    }

    graphTestDriver(argc, argv);

    return 0;
}
