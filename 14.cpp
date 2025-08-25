#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

using Graph = unordered_map<string, unordered_map<string, int>>;
using Heuristic = unordered_map<string, int>;

struct GreedyExitState {
    int estimated;     
    int cost;           
    string node;
    vector<string> path;
};

bool compare_estimated(const GreedyExitState& a, const GreedyExitState& b) {
    return a.estimated < b.estimated;
}

vector<string> branch_and_bound_greedy_exit(const Graph& graph, const string& start, const string& goal, const Heuristic& heuristic)
{
    vector<GreedyExitState> queue = {{heuristic.at(start), 0, start, {start}}};
    while (!queue.empty()) {
        GreedyExitState state = queue.front();
        queue.erase(queue.begin());
        if (state.node == goal) {
            cout << "Best Path: ";
            for (const auto& node : state.path) cout << node << " ";
            cout << "\ncost " << state.cost << endl;
            return state.path;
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
    return {};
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
    branch_and_bound_greedy_exit(graph, "A", "G", heuristic);
    return 0;
}
