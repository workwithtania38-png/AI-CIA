#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <string>
#include <unordered_set>
#include <limits>
using namespace std;


using Graph = unordered_map<string, unordered_map<string, int>>;
using Heuristic = unordered_map<string, int>;

struct AStarState {
    int estimated; // f(n) = g(n) + h(n)
    int current;   // g(n)
    string node;
    vector<string> path;
    bool operator>(const AStarState& other) const {
        return estimated > other.estimated;
    }
};

vector<string> a_star(const Graph& graph, const string& start, const string& goal, const Heuristic& heuristic)
{
    priority_queue<AStarState, vector<AStarState>, greater<AStarState>> queue;
    queue.push({heuristic.at(start), 0, start, {start}});

    int min_cost = numeric_limits<int>::max();
    vector<string> best_path;
    unordered_set<string> visited;

    while (!queue.empty()) {
        auto state = queue.top(); queue.pop();
        if (visited.count(state.node))
            continue;
        visited.insert(state.node);
        if (state.node == goal) {
            if (state.current < min_cost) {
                min_cost = state.current;
                best_path = state.path;
            }
            continue;
        }
        for (const auto& [neighbor, cost] : graph.at(state.node)) {
            if (!visited.count(neighbor)) {
                vector<string> new_path = state.path;
                new_path.push_back(neighbor);
                queue.push({state.current + cost + heuristic.at(neighbor), state.current + cost, neighbor, new_path});
            }
        }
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
    Heuristic heuristic = {
        {"A", 7},
        {"B", 6},
        {"C", 5},
        {"D", 4},
        {"E", 3},
        {"F", 2},
        {"G", 0}
    };
    a_star(graph, "A", "G", heuristic);
    return 0;
}
