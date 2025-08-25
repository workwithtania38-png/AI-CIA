#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
using namespace std;

using Graph = unordered_map<string, unordered_map<string, int>>;
using Heuristic = unordered_map<string, int>;

struct BeamHistoryState {
    string node;
    vector<string> path;
    int cost;
    vector<string> history;  
};

vector<string> beam_search_with_history(const Graph& graph, const string& start, const string& goal, const Heuristic& heuristic, int beam_width = 2)
{
    vector<BeamHistoryState> queue = {{start, {start}, 0, {start}}};
    vector<string> best_path;
    int min_cost = numeric_limits<int>::max();

    while (!queue.empty()) {
        vector<BeamHistoryState> next_level;
        for (const auto& state : queue) {
            if (state.node == goal) {
                if (state.cost < min_cost) {
                    min_cost = state.cost;
                    best_path = state.path;
                }
                continue;
            }

            
            vector<pair<string, int>> neighbors(graph.at(state.node).begin(), graph.at(state.node).end());
            sort(neighbors.begin(), neighbors.end(),
                 [&](const pair<string, int>& a, const pair<string, int>& b) {
                     return heuristic.at(a.first) < heuristic.at(b.first);
                 });

            for (const auto& [neighbor, edge_cost] : neighbors) {
                if (find(state.path.begin(), state.path.end(), neighbor) == state.path.end() &&
                    find(state.history.begin(), state.history.end(), neighbor) == state.history.end()) {
                    vector<string> new_path = state.path;
                    new_path.push_back(neighbor);

                    vector<string> new_history = state.history;
                    new_history.push_back(neighbor);

                    next_level.push_back({neighbor, new_path, state.cost + edge_cost, new_history});
                }
            }
        }

        sort(next_level.begin(), next_level.end(),
             [&](const BeamHistoryState& a, const BeamHistoryState& b) {
                 return heuristic.at(a.node) < heuristic.at(b.node);
             });
        if ((int)next_level.size() > beam_width)
            next_level.resize(beam_width);

        queue = next_level;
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

    beam_search_with_history(graph, "A", "G", heuristic);
    return 0;
}
