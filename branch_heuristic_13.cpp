#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
using namespace std;

using Graph = unordered_map<string, unordered_map<string, int>>;
using Heuristic = unordered_map<string, int>;

struct BnBGreedyState {
    int estimated;     
    int cost;           
    string node;
    vector<string> path;
};


bool compare_estimated(const BnBGreedyState& a, const BnBGreedyState& b) {
    return a.estimated < b.estimated;
}

vector<string> branch_and_bound_greedy(const Graph& graph, const string& start, const string& goal, const Heuristic& heuristic)
{
    vector<BnBGreedyState> queue = {{heuristic.at(start), 0, start, {start}}};
    vector<string> best_path;
    int min_cost = numeric_limits<int>::max();

    while (!queue.empty()) {
        BnBGreedyState state = queue.front();
        queue.erase(queue.begin());
        if (state.node == goal) {
            if (state.cost < min_cost) {
                min_cost = state.cost;
                best_path = state.path;
            }
            continue;
        }
        for (const auto& [neighbor, edge_cost] : graph.at(state.node)) {
            if (find(state.path.begin(), state.path.end(), neighbor) == state.path.end()) {
                vector<string> new_path = state.path;
                new_path.push_back(neighbor);
                queue.push_back({state.cost + edge_cost + heuristic.at(neighbor), state.cost + edge_cost, neighbor, new_path});
            }
        }
        sort(queue.begin(), queue.end(), compare_estimated);
    }

    cout << "Branch and Bound Greedy Best Path: ";
    if (!best_path.empty()) {
        for (const auto& node : best_path) cout << node << " ";
        cout << "with cost " << min_cost << endl;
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
    Heuristic heuristic = {
        {"A", 7},
        {"B", 6},
        {"C", 5},
        {"D", 4},
        {"E", 3},
        {"F", 2},
        {"G", 0}
    };
    branch_and_bound_greedy(graph, "A", "G", heuristic);
    return 0;
}
