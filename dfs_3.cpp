#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <unordered_set>
using namespace std;

using Graph = unordered_map<string, vector<string>>;

bool dfs(const Graph& graph, const string& start, const string& goal,
         vector<string>& path, unordered_set<string>& visited)
{
    path.push_back(start);
    visited.insert(start);

    if (start == goal)
        return true;

    for (const auto& neighbor : graph.at(start)) {
        if (visited.find(neighbor) == visited.end()) {
            if (dfs(graph, neighbor, goal, path, visited))
                return true;
        }
    }
    path.pop_back();
    return false;
}

vector<string> dfs_search(const Graph& graph, const string& start, const string& goal)
{
    vector<string> path;
    unordered_set<string> visited;
    if (dfs(graph, start, goal, path, visited))
        return path;
    else
        return {};
}

int main()
{
    Graph graph = {
        {"A", {"B", "C"}},
        {"B", {"A", "D", "E"}},
        {"C", {"A", "F"}},
        {"D", {"B"}},
        {"E", {"B", "F"}},
        {"F", {"C", "E", "G"}},
        {"G", {"F"}}
    };

    vector<string> result = dfs_search(graph, "A", "G");
    cout << "DFS Path: ";
    if (!result.empty()) {
        for (const auto& node : result)
            cout << node << " ";
    } else {
        cout << "No path found.";
    }
    cout << endl;
    return 0;
}
