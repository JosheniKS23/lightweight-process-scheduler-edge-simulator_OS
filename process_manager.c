#include <stdio.h>
#include <stdlib.h>
#include "process_manager.h"
#include "memory_manager.h"
int global_time = 0; // tracks simulation time
// Create a new process node
Process* create_process(int pid, int burst_time, int memory, int isolation_id, int priority) {
    Process *new_process = (Process*)malloc(sizeof(Process));
    new_process->pid = pid;
    new_process->burst_time = burst_time;
    new_process->remaining_time = burst_time;
    new_process->memory = memory;
    new_process->isolation_id = isolation_id;
    new_process->priority = priority;
    new_process->memory_limit = memory + 20;   // example: allow 20 units buffer
    new_process->memory_used = memory;
    new_process->violation_flag = 0;
    new_process->next = NULL;
    return new_process;
}

// Add a process to the linked list, with container memory allocation check
void add_process(Process **head, int pid, int burst_time, int memory, int isolation_id, int priority) {
    if (!allocate_container_memory(isolation_id, memory)) {
        printf("Process %d could not be created due to container %d memory violation.\n", pid, isolation_id);
        return;
    }

    Process *new_process = create_process(pid, burst_time, memory, isolation_id, priority);
    if (*head == NULL) {
        *head = new_process;
    } else {
        Process *temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_process;
    }
}

// Print all processes in the list
void print_processes(Process *head) {
    printf("=== Process List ===\n");
    Process *temp = head;
    while (temp != NULL) {
        printf("PID: %d | Burst: %d | Memory: %d | IsolationID: %d | Priority: %d\n",
               temp->pid, temp->burst_time, temp->memory, temp->isolation_id, temp->priority);
        temp = temp->next;
    }
}

// To print the gantt chart
void print_gantt_chart(int pids[], int start_times[], int end_times[], int n) {
    printf("\n=== Gantt Chart ===\n");

    // Print process blocks
    for (int i = 0; i < n; i++) {
        printf("| P%d ", pids[i]);
    }
    printf("|\n");

    // Print time markers aligned under each block
    printf("%d", start_times[0]);
    for (int i = 0; i < n; i++) {
        int block_width = 5; // adjust spacing for alignment
        int spaces = block_width + (pids[i] >= 10 ? 1 : 0); // handle multi‑digit PIDs
        for (int j = 0; j < spaces; j++) printf(" ");
        printf("%d", end_times[i]);
    }
    printf("\n");
}

void schedule_round_robin(Process *head, int time_quantum) {
    Process *current = head;
    FILE *log = fopen("violations.log", "a");
    global_time = 0;

    int total_wait = 0, total_turnaround = 0, count = 0;

    // Arrays for Gantt chart
    int pids[200], start_times[200], end_times[200], idx = 0;

    printf("\n=== Scheduling Execution (Round Robin) ===\n");

    while (current != NULL) {
        if (current->remaining_time > 0) {
            int run_time = (current->remaining_time > time_quantum) ? time_quantum : current->remaining_time;
            current->remaining_time -= run_time;

            // Simulate memory usage growth
            current->memory_used += run_time * 2;

            // Check for violation
            if (current->memory_used > current->memory_limit) {
                current->violation_flag = 1;
                int old_priority = current->priority;
                current->priority++; // penalty scheduling

                printf("[WARNING] PID %d exceeded memory limit! Applying penalty.\n", current->pid);
                printf("Penalty applied: PID %d priority reduced from %d → %d\n",
                       current->pid, old_priority, current->priority);

                fprintf(log, "Time: %d | PID: %d | Type: Memory Violation | Used: %d | Limit: %d | Priority: %d\n",
                        global_time, current->pid, current->memory_used, current->memory_limit, current->priority);

                global_time += run_time;
                continue;
            }

            printf("[Time %d–%d] PID %d executed (Remaining: %d, Priority: %d)\n",
                   global_time, global_time + run_time, current->pid, current->remaining_time, current->priority);

            // Record for Gantt chart
            pids[idx] = current->pid;
            start_times[idx] = global_time;
            end_times[idx] = global_time + run_time;
            idx++;

            global_time += run_time;

            if (current->remaining_time == 0) {
                int completion_time = global_time;
                int turnaround_time = completion_time; // arrival = 0
                int waiting_time = turnaround_time - current->burst_time;

                total_wait += waiting_time;
                total_turnaround += turnaround_time;
                count++;

                free_container_memory(current->isolation_id, current->memory);
                printf("Process %d finished, freed %d units. Container %d usage updated.\n",
                       current->pid, current->memory, current->isolation_id);
            }
        }

        current = current->next;
        if (current == NULL) current = head;

        int all_done = 1;
        Process *check = head;
        while (check != NULL) {
            if (check->remaining_time > 0) { all_done = 0; break; }
            check = check->next;
        }
        if (all_done) break;
    }

    fclose(log);

    // ✅ Performance Summary
    double avg_wait = (count > 0) ? (double)total_wait / count : 0;
    double avg_turnaround = (count > 0) ? (double)total_turnaround / count : 0;

    printf("\n=== Performance Summary (Round Robin) ===\n");
    printf("Average Waiting Time: %.2f\n", avg_wait);
    printf("Average Turnaround Time: %.2f\n", avg_turnaround);

    // ✅ Print Gantt Chart
    print_gantt_chart(pids, start_times, end_times, idx);
}

void schedule_sjf(Process *head) {
    printf("\n=== Scheduling Execution (SJF) ===\n");
    int time = 0;
    int total_wait = 0, total_turnaround = 0, count = 0;

    // Arrays for Gantt chart
    int pids[200], start_times[200], end_times[200], idx = 0;

    while (head != NULL) {
        // Find shortest job
        Process *shortest = head;
        Process *prev = NULL, *temp = head, *shortest_prev = NULL;
        while (temp != NULL) {
            if (temp->remaining_time < shortest->remaining_time) {
                shortest = temp;
                shortest_prev = prev;
            }
            prev = temp;
            temp = temp->next;
        }

        int start_time = time;
        int completion_time = time + shortest->remaining_time;
        int turnaround_time = completion_time; // arrival = 0
        int waiting_time = turnaround_time - shortest->burst_time;

        printf("[Time %d–%d] PID %d executed (Burst: %d)\n",
               start_time, completion_time, shortest->pid, shortest->remaining_time);

        // Record for Gantt chart
        pids[idx] = shortest->pid;
        start_times[idx] = start_time;
        end_times[idx] = completion_time;
        idx++;

        total_wait += waiting_time;
        total_turnaround += turnaround_time;
        count++;

        time = completion_time;
        free_container_memory(shortest->isolation_id, shortest->memory);

        if (shortest_prev == NULL) {
            head = shortest->next;
        } else {
            shortest_prev->next = shortest->next;
        }
        free(shortest);
    }

    // ✅ Performance Summary
    double avg_wait = (count > 0) ? (double)total_wait / count : 0;
    double avg_turnaround = (count > 0) ? (double)total_turnaround / count : 0;

    printf("\n=== Performance Summary (SJF) ===\n");
    printf("Average Waiting Time: %.2f\n", avg_wait);
    printf("Average Turnaround Time: %.2f\n", avg_turnaround);

    // ✅ Print Gantt Chart
    print_gantt_chart(pids, start_times, end_times, idx);
}

void schedule_priority(Process *head) {
    printf("\n=== Scheduling Execution (Priority Scheduling) ===\n");
    int time = 0;
    int total_wait = 0, total_turnaround = 0, count = 0;

    // Arrays for Gantt chart
    int pids[200], start_times[200], end_times[200], idx = 0;

    while (head != NULL) {
        // Find highest priority (lowest number)
        Process *highest = head;
        Process *prev = NULL, *temp = head, *highest_prev = NULL;
        while (temp != NULL) {
            if (temp->priority < highest->priority) {
                highest = temp;
                highest_prev = prev;
            }
            prev = temp;
            temp = temp->next;
        }

        int start_time = time;
        int completion_time = time + highest->burst_time;
        int turnaround_time = completion_time; // arrival = 0
        int waiting_time = turnaround_time - highest->burst_time;

        printf("[Time %d–%d] PID %d executed (Priority: %d, Burst: %d)\n",
               start_time, completion_time, highest->pid, highest->priority, highest->burst_time);

        // Record for Gantt chart
        pids[idx] = highest->pid;
        start_times[idx] = start_time;
        end_times[idx] = completion_time;
        idx++;

        total_wait += waiting_time;
        total_turnaround += turnaround_time;
        count++;

        time = completion_time;
        free_container_memory(highest->isolation_id, highest->memory);

        // Remove from list
        if (highest_prev == NULL) {
            head = highest->next;
        } else {
            highest_prev->next = highest->next;
        }
        free(highest);
    }

    // ✅ Performance Summary
    double avg_wait = (count > 0) ? (double)total_wait / count : 0;
    double avg_turnaround = (count > 0) ? (double)total_turnaround / count : 0;

    printf("\n=== Performance Summary (Priority Scheduling) ===\n");
    printf("Average Waiting Time: %.2f\n", avg_wait);
    printf("Average Turnaround Time: %.2f\n", avg_turnaround);

    // ✅ Print Gantt Chart
    print_gantt_chart(pids, start_times, end_times, idx);
}

void schedule_dynamic(Process *head) {
    int total_burst = 0, count = 0;
    int min_priority = 9999, max_priority = -1;
    Process *temp = head;

    // Calculate average burst and priority range
    while (temp != NULL) {
        total_burst += temp->burst_time;
        if (temp->priority < min_priority) min_priority = temp->priority;
        if (temp->priority > max_priority) max_priority = temp->priority;
        count++;
        temp = temp->next;
    }

    double avg_burst = (double)total_burst / count;
    int time_quantum = (int)(avg_burst / 2);
    if (time_quantum < 1) time_quantum = 1;

    // Decision logic
    if (avg_burst < 6) {
        printf("\nDynamic Scheduler Selected: SJF (short jobs detected)\n");
        schedule_sjf(head);
    } else if ((max_priority - min_priority) >= 2) {
        printf("\nDynamic Scheduler Selected: Priority Scheduling (priority differences detected)\n");
        schedule_priority(head);
    } else {
        printf("\nDynamic Scheduler Selected: Round Robin (long jobs detected)\n");
        printf("Adaptive Time Quantum = %d\n", time_quantum);
        schedule_round_robin(head, time_quantum);
    }
}

