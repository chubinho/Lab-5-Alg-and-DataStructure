#include <stdlib.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "graph.h"

static int passed = 0, failed = 0;

#define TEST(name) static void name()
#define ASSERT_EQ(a, b)                                                               \
    do                                                                                \
    {                                                                                 \
        if ((a) != (b))                                                               \
        {                                                                             \
            fprintf(stderr, "FAIL: %s == %s at %s:%d\n", #a, #b, __FILE__, __LINE__); \
            failed++;                                                                 \
            return;                                                                   \
        }                                                                             \
    } while (0)
#define ASSERT_NE(a, b)                                                               \
    do                                                                                \
    {                                                                                 \
        if ((a) == (b))                                                               \
        {                                                                             \
            fprintf(stderr, "FAIL: %s != %s at %s:%d\n", #a, #b, __FILE__, __LINE__); \
            failed++;                                                                 \
            return;                                                                   \
        }                                                                             \
    } while (0)
#define RUN_TEST(name)                                   \
    do                                                   \
    {                                                    \
        fprintf(stdout, "RUN %s\n", #name);     \
        int before = failed;                             \
        name();                                          \
        if (failed == before)                            \
        {                                                \
            fprintf(stdout, "OK %s\n", #name); \
            passed++;                                    \
        }                                                \
        else                                             \
            fprintf(stdout, " FAILED %s\n", #name); \
    } while (0)


TEST(GraphCreateAndAddEdges)
{
    Graph *g = graph_create(4);
    ASSERT_NE(g, nullptr);
    ASSERT_EQ(g->num_vertices, 4);
    ASSERT_EQ(g->num_edges, 0);

    ASSERT_EQ(graph_add_edge(g, 0, 1, 5), 0);
    ASSERT_EQ(graph_add_edge(g, 1, 2, 3), 0);
    ASSERT_EQ(graph_add_edge(g, 2, 3, 7), 0);
    ASSERT_EQ(g->num_edges, 3);

    ASSERT_EQ(g->edges[0].u, 0);
    ASSERT_EQ(g->edges[0].v, 1);
    ASSERT_EQ(g->edges[0].weight, 5);


    ASSERT_EQ(graph_add_edge(g, -1, 1, 10), -1);
    ASSERT_EQ(graph_add_edge(g, 0, 99, 10), -1);

    graph_free(g);
}


TEST(GraphSaveAndLoad)
{
    Graph *orig = graph_create(3);
    graph_add_edge(orig, 0, 1, 10);
    graph_add_edge(orig, 1, 2, 20);
    ASSERT_EQ(graph_save_to_file(orig, "test.txt"), 0);
    graph_free(orig);

    Graph *loaded = graph_load_from_file("test.txt");
    ASSERT_NE(loaded, nullptr);
    ASSERT_EQ(loaded->num_vertices, 3);
    ASSERT_EQ(loaded->num_edges, 2);
    ASSERT_EQ(loaded->edges[0].weight, 10);
    ASSERT_EQ(loaded->edges[1].weight, 20);

    graph_free(loaded);
    remove("test.txt");
}


TEST(DSUBasic)
{
    DSU *dsu = dsu_create(5);
    ASSERT_NE(dsu, nullptr);


    ASSERT_EQ(dsu_find(dsu, 0), 0);
    ASSERT_EQ(dsu_find(dsu, 4), 4);

    dsu_union(dsu, 0, 1);
    ASSERT_EQ(dsu_find(dsu, 0), dsu_find(dsu, 1));
    ASSERT_NE(dsu_find(dsu, 0), dsu_find(dsu, 2));

    dsu_union(dsu, 2, 3);
    dsu_union(dsu, 1, 2);
    ASSERT_EQ(dsu_find(dsu, 0), dsu_find(dsu, 3));

    dsu_free(dsu);
}


TEST(KruskalSimpleMST)
{
    Graph *g = graph_create(4);
    graph_add_edge(g, 0, 1, 10);
    graph_add_edge(g, 0, 2, 6);
    graph_add_edge(g, 0, 3, 5);
    graph_add_edge(g, 1, 3, 15);
    graph_add_edge(g, 2, 3, 4);

    int mst_size;
    Edge *mst = kruskal_mst(g, &mst_size);

    ASSERT_NE(mst, nullptr);
    ASSERT_EQ(mst_size, 3); 


    int total_weight = 0;
    for (int i = 0; i < mst_size; i++)
    {
        total_weight += mst[i].weight;
    }
    ASSERT_EQ(total_weight, 19); // 5+4+10 = 19

    free(mst);
    graph_free(g);
}


TEST(KruskalGraphWithCycle)
{
    Graph *g = graph_create(3);
    graph_add_edge(g, 0, 1, 1);
    graph_add_edge(g, 1, 2, 2);
    graph_add_edge(g, 0, 2, 3); 

    int mst_size;
    Edge *mst = kruskal_mst(g, &mst_size);

    ASSERT_NE(mst, nullptr);
    ASSERT_EQ(mst_size, 2); 

    int total_weight = mst[0].weight + mst[1].weight;
    ASSERT_EQ(total_weight, 3); 

    free(mst);
    graph_free(g);
}

int main()
{
    fprintf(stdout, "RUNNING TESTS\n");

    RUN_TEST(GraphCreateAndAddEdges);
    RUN_TEST(GraphSaveAndLoad);
    RUN_TEST(DSUBasic);
    RUN_TEST(KruskalSimpleMST);
    RUN_TEST(KruskalGraphWithCycle);

    fprintf(stdout, "RESULTS: %d passed, %d failed \n", passed, failed);
    return failed > 0 ? 1 : 0;
}