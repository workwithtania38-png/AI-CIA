#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <tuple>
#include <algorithm>
#include <limits>
using namespace std;

using Graph = unordered_map<string, unordered_map<string, int>>;

struct BnBState {
    int cost;
    string node;
    vector<string> path;
};


bool compare_cost(const BnBState& a, const BnBState& b) {
    return a.cost < b.cost;
}

vector<string> branch_and_bound(const Graph& graph, const string& start, const string& goal)
{
    vector<BnBState> queue = {{0, start, {start}}};
    vector<string> best_path;
    int min_cost = numeric_limits<int>::max();

    while (!queue.empty()) {
        BnBState state = queue.front();
        queue.erase(queue.begin());

        if (state.node == goal) {
            if (state.cost < min_cost) {
                min_cost = state.cost;
                best_path = state.path;
            }
            continue;
        }

        for (const auto& [neighbor, cost] : graph.at(state.node)) {
            if (find(state.path.begin(), state.path.end(), neighbor) == state.path.end()) {
                vector<string> new_path = state.path;
                new_path.push_back(neighbor);
                queue.push_back({state.cost + cost, neighbor, new_path});
            }
        }
        sort(queue.begin(), queue.end(), compare_cost);
    }

    cout << "Best Path: ";
    if (!best_path.empty()) {
        for (const auto& node : best_path) cout << node << " ";
        cout << "\ncost " << min_cost << endl;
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
    branch_and_bound(graph, "A", "G");
    return 0;
}
