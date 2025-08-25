#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <unordered_set>
using namespace std;

using Graph = unordered_map<string, vector<string>>;

vector<string> bfs_path(const Graph& graph, const string& start, const string& goal)
{
    queue<vector<string>> q;
    q.push({start});
    unordered_set<string> visited;
    visited.insert(start);

    while (!q.empty()) {
        vector<string> path = q.front(); q.pop();
        string node = path.back();
        if (node == goal) {
            cout << "BFS Path: ";
            for (const auto& n : path) cout << n << " ";
            cout << endl;
            return path;
        }
        for (const auto& neighbor : graph.at(node)) {
            if (visited.count(neighbor) == 0) {
                visited.insert(neighbor);
                vector<string> new_path = path;
                new_path.push_back(neighbor);
                q.push(new_path);
            }
        }
    }
    cout << "No BFS path found." << endl;
    return {};
}

vector<string> dfs_path(const Graph& graph, const string& start, const string& goal)
{
    stack<vector<string>> s;
    s.push({start});
    unordered_set<string> visited;

    while (!s.empty()) {
        vector<string> path = s.top(); s.pop();
        string node = path.back();
        if (node == goal) {
            cout << "DFS Path: ";
            for (const auto& n : path) cout << n << " ";
            cout << endl;
            return path;
        }
        if (visited.count(node)) continue;
        visited.insert(node);
        for (const auto& neighbor : graph.at(node)) {
            if (find(path.begin(), path.end(), neighbor) == path.end()) {
                vector<string> new_path = path;
                new_path.push_back(neighbor);
                s.push(new_path);
            }
        }
    }
    cout << "No DFS path found." << endl;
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

    bfs_path(graph, "A", "G");
    dfs_path(graph, "A", "G");

    return 0;
}
