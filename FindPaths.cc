#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

#include "graph.h"

using namespace std;

// driver function for q2
int pathfindDriver(int argc, char **argv)
{

    // Begin your code here. Feel free to add any helper functions or classes you need,
    // as long as we only have to call this function to run the specified assignment.

    string graph_file = argv[1];
    int start = stoi(argv[2]);

    Graph graph;
    graph.readFromFile(graph_file);

    vector<double> dist;
    vector<int> previous;

    graph.dijkstra(start, dist, previous);

    for (int target = 1; target <= graph.vertextCount(); ++target)
    {
        cout << target << ": ";

        if (dist[target] == numeric_limits<double>::infinity())
        {
            cout << "not_possible" << endl;
        }
        else
        {
            vector<int> path = graph.buildPath(start, target, previous);
            for (int vertex : path)
            {
                cout << vertex << " ";
            }
            cout << "cost: " << fixed << setprecision(1) << dist[target] << endl;
        }
    }
    return 0;
}

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        cout << "Usage: " << argv[0] << " <GRAPH_FILE>" << "<STARTING_VERTEX>" << endl;
        return 0;
    }

    pathfindDriver(argc, argv);

    return 0;
}
