#include <iostream>
#include <fstream> // for file streaming
#include <cstdio>  // for remove and rename
#include <algorithm>
using namespace std;

#include "state.h"
#include "graph.h"
#include "menu.h"
#include "route.h"
#include "places.h"

vector<pair<double, double>> nodes; // each node has (lon, lat)
vector<vector<Edge>> adj;           // adjacency list
unordered_map<string, int> ids;     // unique coordinate pair is a node
vector<string> roadName;            // store road names
vector<Place> allPlaces;            // store places with district and town

int main()
{
    cout << endl
         << '\t' << '\t' << "Find the Shortest Route from your Place to Destination" << endl;
    // load roads from csv and built an adjacency list
    loadRoads("Karachi_Roads.csv");
    // load places from csv
    loadPlaces("Karachi_Places.csv");

    // User select the source and destination
    cout << "Choose Source: " << endl;
    Place s = pickPlace();
    cout << "Choose Destination: " << endl;
    Place d = pickPlace();

    // Find the nearest road
    int src = nearestNode(s.lon, s.lat);
    int dest = nearestNode(d.lon, d.lat);

    DijkstraResult res = dijkstra(src, dest);
    if (!res.reachable)
    {
        cout << "Destination not reachable: " << d.name << endl;
    }
    else
    {
        cout << "Destination Reached: " << d.name << endl;
    }

    // opens the json file
    ofstream file("temp.json");
    if (!file)
    {
        cerr << "Could not create temp.json" << endl;
        return 1;
    }

    // creates the json object
    file << "{\n";

    file << "  \"reachable\": " << (res.reachable ? "true" : "false") << ",\n";
    if (res.reachable)
    {
        file << "  \"distance\": " << res.distance << ",\n";
    }
    else
    {
        file << "  \"distance\": null,\n";
    }

    // source and destination coords
    file << "  \"source\": [" << s.lat << ", " << s.lon << "],\n";
    file << "  \"destination\": [" << d.lat << ", " << d.lon << "],\n";

    // explored nodes to draw a path
    file << "  \"exploredCount\": " << res.exploredOrder.size() << ",\n";
    file << "  \"exploredOrder\": [";
    bool startPoint = true;
    for (size_t i = 0; i < res.exploredOrder.size(); i++)
    {
        int id = res.exploredOrder[i];
        if (!startPoint)
        {
            file << ", ";
        }
        file << "[" << nodes[id].second << ", " << nodes[id].first << "]";
        startPoint = false;
    }
    file << "],\n";

    // path from source to destination
    file << "  \"path\": [";
    for (size_t i = 0; i < res.path.size(); i++)
    {
        int id = res.path[i];
        if (i > 0)
            file << ", ";
        file << "[" << nodes[id].second << ", " << nodes[id].first << "]";
    }
    file << "]\n";
    file << "}\n";

    // close the file
    file.close();
    if (!file)
    {
        cerr << "Failed closing temp.json" << endl;
        return 1;
    }

    remove("route-map.json");
    rename("temp.json", "route-map.json");
}
