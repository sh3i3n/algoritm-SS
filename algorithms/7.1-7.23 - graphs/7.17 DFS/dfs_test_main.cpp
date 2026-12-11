#include "7.17 DFS(no recursion(ya psih)).cpp"
#include <initializer_list>
#include <iostream>
#include <string_view>
#include <utility>
#include <vector>

void print_trace(const char* label, const std::vector<int>& trace)
{
    std::cerr << label;
    for (int event : trace) {
        std::cerr << ' ' << std::showpos << event;
    }
    std::cerr << std::noshowpos << '\n';
}

void print_visit_order(int start, const std::vector<int>& trace)
{
    std::cout << "DFS(" << start << "):";
    for (int event : trace) {
        if (event > 0) {
            std::cout << ' ' << event;
        }
    }
    std::cout << "\nExit order:";
    for (int event : trace) {
        if (event < 0) {
            std::cout << ' ' << -event;
        }
    }
    std::cout << '\n';
}

void free_edges(graph& g)
{
    for (int v = 1; v <= g.nvertices; ++v) {
        while (g.edges[v]) {
            edgenode* edge = g.edges[v];
            g.edges[v] = edge->next;
            delete edge;
        }
    }
}

int test_dfs(const char* name, int vertices, bool directed, int start,
             std::initializer_list<std::pair<int, int>> edges,
             const std::vector<int>& expected)
{
    graph g{};
    initialize_graph(&g, directed);
    g.nvertices = vertices;
    for (auto [from, to] : edges) {
        insert_edge(&g, from, to, g.directed);
    }

    std::vector<int> actual;
    DFS(&g, start, &actual);
    std::cout << name << (directed ? " (directed)\n" : " (undirected)\n");
    print_graph(&g);
    print_visit_order(start, actual);
    free_edges(g);

    if (actual == expected) {
        std::cout << "PASS\n\n";
        return 0;
    }
    std::cerr << "FAIL  " << name << '\n';
    print_trace("  expected:", expected);
    print_trace("  actual:  ", actual);
    return 1;
}

int run_tests()
{
    // insert_edge добавляет ребро в начало списка смежности.
    int failures = 0;
    failures += test_dfs("single vertex", 1, true, 1, {}, {1, -1});
    failures += test_dfs("chain", 3, true, 1, {{1, 2}, {2, 3}}, {1, 2, 3, -3, -2, -1});
    failures += test_dfs("diamond", 4, true, 1, {{1, 3}, {1, 2}, {2, 4}, {3, 4}},
                         {1, 2, 4, -4, -2, 3, -3, -1});
    failures += test_dfs("directed cycle", 3, true, 1, {{1, 2}, {2, 3}, {3, 1}},
                         {1, 2, 3, -3, -2, -1});
    failures += test_dfs("self-loop", 1, true, 1, {{1, 1}}, {1, -1});
    failures += test_dfs("parallel edges", 2, true, 1, {{1, 2}, {1, 2}}, {1, 2, -2, -1});
    failures += test_dfs("undirected disconnected graph", 5, false, 4, {{1, 2}, {3, 4}, {4, 5}},
                         {4, 5, -5, 3, -3, -4});
    return failures == 0 ? 0 : 1;
}

int run_input(graph& g)
{
    int vertices, edges;
    std::cout << (g.directed ? "Directed" : "Undirected") << " graph. Enter vertex count and edge count:\n";
    if (!(std::cin >> vertices >> edges) || vertices < 1 || vertices > MAXV || edges < 0) {
        std::cerr << "Expected 1.." << MAXV << " vertices and a nonnegative edge count.\n";
        return 1;
    }
    g.nvertices = vertices;
    if (edges > 0) {
        std::cout << "Enter " << edges << " edges as pairs (from to):\n";
    }
    for (int i = 0; i < edges; ++i) {
        int from, to;
        if (!(std::cin >> from >> to) || from < 1 || from > vertices || to < 1 || to > vertices) {
            std::cerr << "Edge " << i + 1 << " needs two vertices in 1.." << vertices << ".\n";
            return 1;
        }
        insert_edge(&g, from, to, g.directed);
    }
    std::cout << "Enter the starting vertex:\n";
    int start;
    if (!(std::cin >> start) || start < 1 || start > vertices) {
        std::cerr << "Expected a starting vertex in 1.." << vertices << ".\n";
        return 1;
    }
    std::vector<int> trace;
    DFS(&g, start, &trace);
    print_visit_order(start, trace);
    return 0;
}

int main(int argc, char* argv[])
{
    if (argc == 2 && std::string_view(argv[1]) == "--tests") {
        return run_tests();
    }
    const bool directed = argc == 2 && std::string_view(argv[1]) == "--directed";
    if (argc > 1 && !directed) {
        std::cerr << "Usage: DFStest [--directed | --tests]\n";
        return 1;
    }
    graph g{};
    initialize_graph(&g, directed);
    int result = run_input(g);
    free_edges(g);
    return result;
}
