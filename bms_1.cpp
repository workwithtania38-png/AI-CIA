#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <limits>
using namespace std;

using Graph = unordered_map<string, unordered_map<string, int>>;
using Path = vector<string>;

void dfs(const Graph& graph, const string& node, const string& goal,
         vector<string> visited, vector<string> path, vector<vector<string>>& all_paths)
{
    if (node == goal) {
        path.push_back(node);
        all_paths.push_back(path);
        return;
    }
    auto neighbors_it = graph.find(node);
    if (neighbors_it != graph.end()) {
        for (const auto& [neighbor, cost] : neighbors_it->second) {
            if (find(visited.begin(), visited.end(), neighbor) == visited.end()) {
                vector<string> v_copy = visited;
                v_copy.push_back(neighbor);
                vector<string> p_copy = path;
                p_copy.push_back(node);
                dfs(graph, neighbor, goal, v_copy, p_copy, all_paths);
            }
        }
    }
}

vector<string> british_museum_search(const Graph& graph, const string& start, const string& goal)
{
    vector<vector<string>> all_paths;
    dfs(graph, start, goal, {}, {}, all_paths);

    vector<string> best_path;
    int min_cost = numeric_limits<int>::max();

    for (const auto& path : all_paths) {
        int cost = 0;
        for (size_t i = 0; i < path.size() - 1; ++i) {
            cost += graph.at(path[i]).at(path[i + 1]);
        }
        if (cost < min_cost) {
            min_cost = cost;
            best_path = path;
        }
    }
    if (best_path.empty()) {
        cout << "No path found." << endl;
    } else {
        cout << "Best Path: ";
        for (const auto& node : best_path) {
            cout << node << " ";
        }
        cout << "\nCost: " << min_cost << endl;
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
    british_museum_search(graph, "A", "G");
    return 0;
}
