#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <string>
#include <limits>
using namespace std;


using Graph = unordered_map<string, unordered_map<string, int>>;
using Path = vector<string>;


struct BFSState {
    string node;
    vector<string> path;
    int cost;
};

vector<string> bfs(const Graph& graph, const string& start, const string& goal)
{
    queue<BFSState> q;
    q.push({start, {start}, 0});
    vector<string> best_path;
    int min_cost = numeric_limits<int>::max();

    while (!q.empty()) {
        BFSState state = q.front(); q.pop();

        if (state.node == goal) {
            if (state.cost < min_cost) {
                min_cost = state.cost;
                best_path = state.path;
            }
            continue;
        }

        auto& neighbors = graph.at(state.node);
        for (const auto& [neighbor, cost] : neighbors) {
            if (find(state.path.begin(), state.path.end(), neighbor) == state.path.end()) {
                vector<string> new_path = state.path;
                new_path.push_back(neighbor);
                q.push({neighbor, new_path, state.cost + cost});
            }
        }
    }

    cout << "Best Path: ";
    for(const auto& node : best_path) cout << node << " ";
    cout << "\nCost: " << min_cost << endl;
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
    bfs(graph, "A", "G");
    return 0;
}
