#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <unordered_set>
using namespace std;

using Graph = unordered_map<string, vector<string>>;

bool dfs_history_util(const Graph& graph, const string& node, const string& goal,
                     vector<string>& path, vector<string>& history)
{
    path.push_back(node);
    history.push_back(node);

    if (node == goal)
        return true;

    for (const auto& neighbor : graph.at(node)) {
        if (find(history.begin(), history.end(), neighbor) == history.end()) {
            if (dfs_history_util(graph, neighbor, goal, path, history))
                return true;
        }
    }
    path.pop_back();
    return false;
}

vector<string> dfs_history(const Graph& graph, const string& start, const string& goal)
{
    vector<string> path;
    vector<string> history;
    dfs_history_util(graph, start, goal, path, history);

    cout << "DFS History Path: ";
    if (!path.empty()) {
        for (const auto& node : path) cout << node << " ";
        cout << endl;
    } else {
        cout << "No path found." << endl;
    }
    return path;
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

    dfs_history(graph, "A", "G");
    return 0;
}
