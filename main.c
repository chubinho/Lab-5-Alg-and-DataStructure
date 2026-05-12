#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"

void print_menu()
{
    printf("\n--- Graph CLI ---\n");
    printf("1. Load graph from file\n");
    printf("2. Save graph to file\n");
    printf("3. Add edge\n");
    printf("4. Print graph\n");
    printf("5. Compute MST\n");
    printf("6. Save MST to file\n");
    printf("7. Exit\n");
    printf("Choice: ");
}

int main()
{
    Graph *graph = NULL;
    Edge *mst = NULL;
    int mst_size = 0;
    int total_weight = 0;
    int op;
    char filename[256];
    int u, v, weight;

    while (1)
    {
        print_menu();
        if (scanf("%d", &op) != 1)
            break;

        if (op == 7)
            break;

        switch (op)
        {
        case 1:
            printf("Enter filename: ");
            scanf("%s", filename);
            if (graph)
            {
                graph_free(graph);
                graph = NULL;
            }
            if (mst)
            {
                free(mst);
                mst = NULL;
                mst_size = 0;
            }
            graph = graph_load_from_file(filename);
            if (graph)
                printf("Graph loaded from %s\n", filename);
            else
                printf("Error: Cannot load graph from %s\n", filename);
            break;

        case 2:
            if (!graph)
            {
                printf("No graph loaded.\n");
                break;
            }
            printf("Enter filename: ");
            scanf("%s", filename);
            if (graph_save_to_file(graph, filename) == 0)
                printf("Graph saved to %s\n", filename);
            else
                printf("Error: Cannot save graph\n");
            break;

        case 3:
            if (!graph)
            {
                printf("No graph loaded. Load or create one first.\n");
                break;
            }
            printf("Enter edge (u v weight): ");
            if (scanf("%d %d %d", &u, &v, &weight) == 3)
            {
                if (graph_add_edge(graph, u, v, weight) == 0)
                    printf("Edge %d - %d (weight: %d) added.\n", u, v, weight);
                else
                    printf("Error: Invalid edge (check vertex indices).\n");
            }
            break;

        case 4:
            if (!graph)
            {
                printf("No graph loaded.\n");
                break;
            }
            graph_print(graph);
            break;

        case 5:
            if (!graph)
            {
                printf("No graph loaded.\n");
                break;
            }
            if (mst)
            {
                free(mst);
                mst = NULL;
            }
            mst = kruskal_mst(graph, &mst_size);
            if (mst)
            {
                total_weight = 0;
                for (int i = 0; i < mst_size; i++){
                    printf("  %d - %d (weight: %d)\n", mst[i].u, mst[i].v, mst[i].weight);
                    total_weight += mst[i].weight;
                }
                    
                printf("MST computed: %d edges, total weight: %d\n", mst_size, total_weight);
            }
            else
            {
                printf("Error: Cannot compute MST\n");
            }
            break;

        case 6:
            if (!mst)
            {
                printf("No MST computed. Run option 5 first.\n");
                break;
            }
            printf("Enter filename: ");
            scanf("%s", filename);
            if (save_mst_result(mst, mst_size, total_weight, filename) == 0)
                printf("MST saved to %s\n", filename);
            else
                printf("Error: Cannot save MST\n");
            break;

        default:
            printf("Invalid choice.\n");
        }
    }

    if (mst)
        free(mst);
    if (graph)
        graph_free(graph);

    return 0;
}