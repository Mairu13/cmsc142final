/*
    CMSC 142 ST-3L FINAL PROJECT: Minimum Sequencing with Release Times

    Members:
    Alde, Mark Kennard
    Ramos, John Miles
*/

/*
 * Greedy Solution for Minimum Sequencing with Release Times
 * Always pick the available task with the highest (Weight / Processing Time) ratio.
 * Time Complexity: O(n^2)
 */

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct {
    int id;
    int release_time;
    int processing_time;
    int weight;
    int is_completed; 
} Task;

int n;
Task *tasks;
int *greedy_schedule;

void greedy_solve() {
    int current_time = 0;
    int completed_count = 0;
    
    while (completed_count < n) {
        int best_task_idx = -1;
        double best_ratio = -1.0;
        int next_earliest_release = INT_MAX;
        
        // Find the best available task
        for (int i = 0; i < n; i++) {
            if (!tasks[i].is_completed) {
                // If the task is available right now
                if (tasks[i].release_time <= current_time) {
                    double ratio = (double)tasks[i].weight / tasks[i].processing_time;
                    if (ratio > best_ratio) {
                        best_ratio = ratio;
                        best_task_idx = i;
                    }
                } 
                // If not available, track the next closest release time
                else if (tasks[i].release_time < next_earliest_release) {
                    next_earliest_release = tasks[i].release_time;
                }
            }
        }
        
        // If no tasks are currently available, fast-forward time to the next release
        if (best_task_idx == -1) {
            current_time = next_earliest_release;
        } else {
            // Process the chosen task
            greedy_schedule[completed_count] = best_task_idx;
            tasks[best_task_idx].is_completed = 1;
            current_time += tasks[best_task_idx].processing_time;
            completed_count++;
        }
    }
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
    printf("=== Greedy Solution (W/P Ratio) ===\n\n");
    
    n = 5;
    tasks = malloc(n * sizeof(Task));
    greedy_schedule = malloc(n * sizeof(int));

    // ID, Release time, Processing time, Weight, is completed
    tasks[0] = (Task){1, 0, 8, 1, 0};
    tasks[1] = (Task){2, 1, 1, 10, 0};
    tasks[2] = (Task){3, 0, 3, 2, 0};
    tasks[3] = (Task){4, 5, 2, 4, 0};
    tasks[4] = (Task){5, 0, 4, 3, 0};
    
    greedy_solve();
    print_schedule(greedy_schedule, "Greedy Schedule");
    
    free(tasks);
    free(greedy_schedule);
    return 0;
}