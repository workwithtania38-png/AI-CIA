#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <limits>
#include <algorithm>
using namespace std;

using Graph = unordered_map<string, unordered_map<string, int>>;
using Heuristic = unordered_map<string, int>;

vector<string> hill_climbing(const Graph& graph, const string& start, const string& goal, const Heuristic& heuristic)
{
    vector<string> path = {start};
    string current = start;
    int cost = 0;

    while (current != goal) {
        const auto& neighbors = graph.at(current);
        if (neighbors.empty())
            break;

        
        auto next_node_it = min_element(neighbors.begin(), neighbors.end(),
            [&](const pair<string, int>& a, const pair<string, int>& b) {
                return heuristic.at(a.first) < heuristic.at(b.first);
            });

        string next_node = next_node_it->first;
        cost += next_node_it->second;
        path.push_back(next_node);
        current = next_node;

        if (current == goal)
            break;
    }

    cout << "Best Path: ";
    for (const auto& node : path) cout << node << " ";
    cout << "\ncost " << cost << endl;

    return path;
}

int main()
{
    Graph graph = {
        {"A", {{"B", 2}, {"C", 3}}},
        {"B", {{"A", 2}, {"D", 1}, {"E", 5}}},
        {"C", {{"A", 3}, {"F", 4}}},
        {"D", {{"B", 1}, {"G", 2}}},
        {"E", {{"B", 5}, {"G", 3}}},
        {"F", {{"C", 4}, {"G", 6}}},
        {"G", {{"D", 2}, {"E", 3}, {"F", 6}}}
    };
    Heuristic heuristic = {
        {"A", 7},
        {"B", 6},
        {"C", 5},
        {"D", 4},
        {"E", 3},
        {"F", 2},
        {"G", 0}
    };

    hill_climbing(graph, "A", "G", heuristic);
    return 0;
}
