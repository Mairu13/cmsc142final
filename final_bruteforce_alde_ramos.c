/*
    CMSC 142 ST-3L FINAL PROJECT: Minimum Sequencing with Release Times

    Members:
    Alde, Mark Kennard
    Ramos, John Miles
*/

/*
 * Brute-Force Solution for Minimum Sequencing with Release Times
 * Time Complexity: O(n! * n)
 */

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

typedef struct {
    int id;
    int release_time;
    int processing_time;
    int weight;
} Task;

int n;
Task *tasks;
int *best_schedule;
long long best_cost;

// Calculate weighted completion time for a given schedule
long long calculate_cost(int *schedule) {
    long long cost = 0;
    int current_time = 0;
    
    for (int i = 0; i < n; i++) {
        int task_idx = schedule[i];
        
        if (current_time < tasks[task_idx].release_time) {
            current_time = tasks[task_idx].release_time;
        }
        
        current_time += tasks[task_idx].processing_time;
        cost += (long long)tasks[task_idx].weight * current_time;
    }
    
    return cost;
}

// Generate all permutations using Heap's algorithm
void permute(int size, int *current) {
    if (size == 1) {
        long long cost = calculate_cost(current);
        if (cost < best_cost) {
            best_cost = cost;
            memcpy(best_schedule, current, n * sizeof(int));
        }
        return;
    }
    
    for (int i = 0; i < size; i++) {
        permute(size - 1, current);
        
        if (size % 2 == 1) {
            int temp = current[0];
            current[0] = current[size - 1];
            current[size - 1] = temp;
        } else {
            int temp = current[i];
            current[i] = current[size - 1];
            current[size - 1] = temp;
        }
    }
}

void brute_force_solve() {
    int *current = malloc(n * sizeof(int));
    
    for (int i = 0; i < n; i++) {
        current[i] = i;
    }
    
    best_cost = LLONG_MAX;
    permute(n, current);
    
    free(current);
}

void print_schedule(int *schedule, const char *label) {
    printf("\n%s:\n", label);
    printf("Order: ");
    
    int current_time = 0;
    long long total_cost = 0;
    
    for (int i = 0; i < n; i++) {
        int idx = schedule[i];
        printf("T%d ", tasks[idx].id);
    }
    
    printf("\n\n%-6s %-8s %-8s %-10s %-12s %-15s\n", 
           "Task", "Release", "Start", "End", "Weight", "Weighted Cost");
    printf("--------------------------------------------------------------\n");
    
    current_time = 0;
    for (int i = 0; i < n; i++) {
        int idx = schedule[i];
        int start = current_time;
        
        if (start < tasks[idx].release_time) {
            start = tasks[idx].release_time;
        }
        
        int end = start + tasks[idx].processing_time;
        long long weighted = (long long)tasks[idx].weight * end;
        total_cost += weighted;
        
        printf("T%-5d %-8d %-8d %-10d %-12d %-15lld\n",
               tasks[idx].id, tasks[idx].release_time, 
               start, end, tasks[idx].weight, weighted);
        
        current_time = end;
    }
    
    printf("--------------------------------------------------------------\n");
    printf("Total Weighted Completion Time: %lld\n", total_cost);
}

int main() {
    printf("=== Minimum Sequencing with Release Times ===\n");
    printf("=== Brute-Force Solution (Optimal) ===\n\n");
    
    n = 5;
    tasks = malloc(n * sizeof(Task));
    best_schedule = malloc(n * sizeof(int));
    
    tasks[0] = (Task){1, 0, 8, 1};
    tasks[1] = (Task){2, 1, 1, 10};
    tasks[2] = (Task){3, 0, 3, 2};
    tasks[3] = (Task){4, 5, 2, 4};
    tasks[4] = (Task){5, 0, 4, 3};
    
    brute_force_solve();
    print_schedule(best_schedule, "Optimal Schedule");
    
    free(tasks);
    free(best_schedule);
    return 0;
}