#ifndef PROCESS_MANAGER_H
#define PROCESS_MANAGER_H

typedef struct Process {
    int pid;
    int burst_time;
    int remaining_time;
    int memory;
    int isolation_id;
    int priority;
    int memory_limit;
    int memory_used;
    int violation_flag;
    int completion_time;
    int turnaround_time;
    int waiting_time;
    struct Process *next;
} Process;

Process* create_process(int pid, int burst_time, int memory, int isolation_id, int priority);
void add_process(Process **head, int pid, int burst_time, int memory, int isolation_id, int priority);
void print_processes(Process *head);
void schedule_round_robin(Process *head, int time_quantum);
void schedule_sjf(Process *head);
void schedule_priority(Process *head);
void schedule_dynamic(Process *head);

#endif
