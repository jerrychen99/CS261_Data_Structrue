/*
 * In this file, you'll implement Dijkstra's algorithm to find the least
 * expensive paths in the graph defined in `airports.dat`.  Don't forget to
 * include your name and @oregonstate.edu email address below.
 *
 * Name: I-Cheng Chen
 * Email: chenic@oregonstate.edu
 */

#include <stdio.h>
#include <stdlib.h>
#include "pq.h"

#define DATA_FILE "airports.dat"
#define LIMIT 1000000

void dijkstra(int n_nodes, int n_edges, int** graph, int start_node) {
    int* distances = malloc(n_nodes * sizeof(int));      
    int* visited = malloc(n_nodes * sizeof(int));        
    int* predecessors = malloc(n_nodes * sizeof(int));    

    for (int i = 0; i < n_nodes; i++) {
        distances[i] = LIMIT;
        visited[i] = 0;
        predecessors[i] = -1;
    }

    distances[start_node] = 0;
    struct pq* priority_queue = pq_create();

    pq_insert(priority_queue, (void*)(size_t)start_node, 0);

    while (!pq_isempty(priority_queue)) {
        int current_node = (int)(size_t)pq_remove_first(priority_queue);

        if (visited[current_node]) continue;
        visited[current_node] = 1;

        for (int i = 0; i < n_nodes; i++) {
            if (graph[current_node][i] > 0 && !visited[i]) {  
                int new_distance = distances[current_node] + graph[current_node][i];
                if (new_distance < distances[i]) {
                    distances[i] = new_distance;
                    predecessors[i] = current_node;
                    pq_insert(priority_queue, (void*)(size_t)i, new_distance);
                }
            }
        }
    }

    for (int i = 0; i < n_nodes; i++) {
        if (distances[i] == LIMIT) {
            printf("No flights available to city %d\n", i);
        } else {
            printf("Shortest path to city %d: %d\n", i, distances[i]);
        }
    }

    pq_free(priority_queue);
    free(distances);
    free(visited);
    free(predecessors);
}

int main(int argc, char const *argv[]) {
	/*
	 * Open file and read the first two int: num of nodes, num of edges
	 */
	int n_nodes, n_edges;
	FILE* file = fopen(DATA_FILE, "r");
	fscanf(file, " %d %d ", &n_nodes, &n_edges);
	
	int** graph = malloc(n_nodes * sizeof(int*));
    for (int i = 0; i < n_nodes; i++) {
        graph[i] = calloc(n_nodes, sizeof(int));
    }

    for (int i = 0; i < n_edges; i++) {
        int src, dest, cost;
        fscanf(file, " %d %d %d ", &src, &dest, &cost);
        graph[src][dest] = cost;
    }

	int start_node;
    printf("Enter the starting node: ");
    scanf("%d", &start_node);

    dijkstra(n_nodes, n_edges, graph, start_node);

    for (int i = 0; i < n_nodes; i++) {
        free(graph[i]);
    }
    free(graph);

	fclose(file);

	 
  return 0;
}
