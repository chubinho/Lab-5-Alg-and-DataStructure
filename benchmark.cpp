#include <benchmark/benchmark.h>
#include "graph.h"
#include <random>
#include <cstdio>

static Graph *create_random_graph(int vertices, int edges)
{
    Graph *graph = graph_create(vertices);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> vertex_dist(0, vertices - 1);
    std::uniform_int_distribution<> weight_dist(1, 100);

    int added = 0;
    while (added < edges)
    {
        int u = vertex_dist(gen);
        int v = vertex_dist(gen);
        if (u != v)
        {
            int weight = weight_dist(gen);
            if (graph_add_edge(graph, u, v, weight) == 0)
            {
                added++;
            }
        }
    }
    return graph;
}

static void BM_Kruskal_SmallGraph(benchmark::State &state)
{
    Graph *graph = create_random_graph(100, 200);

    for (auto _ : state)
    {
        int mst_size;
        Edge *mst = kruskal_mst(graph, &mst_size);
        benchmark::DoNotOptimize(mst);
        benchmark::ClobberMemory();
        free(mst);
    }

    graph_free(graph);
}
BENCHMARK(BM_Kruskal_SmallGraph);

static void BM_Kruskal_MediumGraph(benchmark::State &state)
{
    Graph *graph = create_random_graph(1000, 3000);

    for (auto _ : state)
    {
        int mst_size;
        Edge *mst = kruskal_mst(graph, &mst_size);
        benchmark::DoNotOptimize(mst);
        benchmark::ClobberMemory();
        free(mst);
    }

    graph_free(graph);
}
BENCHMARK(BM_Kruskal_MediumGraph);

static void BM_Kruskal_DenseGraph(benchmark::State &state)
{
    int vertices = state.range(0);
    int edges = vertices * (vertices - 1) / 4;
    Graph *graph = create_random_graph(vertices, edges);

    for (auto _ : state)
    {
        int mst_size;
        Edge *mst = kruskal_mst(graph, &mst_size);
        benchmark::DoNotOptimize(mst);
        benchmark::ClobberMemory();
        free(mst);
    }

    graph_free(graph);
}
BENCHMARK(BM_Kruskal_DenseGraph)->Range(100, 1000);

static void BM_GraphLoadFromFile(benchmark::State &state)
{
    Graph *temp_graph = create_random_graph(500, 1000);
    graph_save_to_file(temp_graph, "benchmark_temp.txt");
    graph_free(temp_graph);

    for (auto _ : state)
    {
        Graph *graph = graph_load_from_file("benchmark_temp.txt");
        benchmark::DoNotOptimize(graph);
        benchmark::ClobberMemory();
        graph_free(graph);
    }

    remove("benchmark_temp.txt");
}
BENCHMARK(BM_GraphLoadFromFile);

BENCHMARK_MAIN();