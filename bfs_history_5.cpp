#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <string>
#include <limits>
#include <algorithm>
using namespace std;

using Graph = unordered_map<string, unordered_map<string, int>>;

struct BFSHistoryState {
    string node;
    vector<string> path;
    int cost;
    vector<string> history; 
};

vector<string> bfs_history(const Graph& graph, const string& start, const string& goal)
{
    queue<BFSHistoryState> q;
    q.push({start, {start}, 0, {start}});
    vector<string> best_path;
    int min_cost = numeric_limits<int>::max();

    while (!q.empty()) {
        BFSHistoryState state = q.front();
        q.pop();

        if (state.node == goal) {
            if (state.cost < min_cost) {
                min_cost = state.cost;
                best_path = state.path;
            }
            continue;
        }

        for (const auto& [neighbor, edge_cost] : graph.at(state.node)) {
          
            if (find(state.history.begin(), state.history.end(), neighbor) == state.history.end()) {
                vector<string> new_path = state.path;
                new_path.push_back(neighbor);

                vector<string> new_history = state.history;
                new_history.push_back(neighbor);

                q.push({neighbor, new_path, state.cost + edge_cost, new_history});
            }
        }
    }

    cout << "Best Path: ";
    if (!best_path.empty()) {
        for (const auto& node : best_path) cout << node << " ";
        cout << "\nCost: " << min_cost << endl;
    } else {
        cout << "No path found." << endl;
    }
    return best_path;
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

    bfs_history(graph, "A", "G");
    return 0;
}
