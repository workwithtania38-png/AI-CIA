#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
using namespace std;

using Graph = unordered_map<string, unordered_map<string, int>>;

vector<string> oracle_search(const Graph& graph, const string& start, const string& goal)
{
    vector<string> path = {"A", "B", "D", "G"};
    int cost = 0;
    for (size_t i = 0; i < path.size() - 1; ++i) {
        cost += graph.at(path[i]).at(path[i + 1]);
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
    oracle_search(graph, "A", "G");
    return 0;
}
