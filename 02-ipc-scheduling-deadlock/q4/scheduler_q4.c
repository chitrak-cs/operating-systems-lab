// Q4: CPU scheduler (FCFS, non-preemptive priority, round robin) reading jobs from a file
// usage: ./scheduler_q4 jobs.txt
#include <stdio.h>
#include <stdlib.h>

#define MAX 20          // max jobs, and max bursts per job
#define SLICE 16        // round robin time slice

// the three algorithms
#define FCFS 0
#define PRIORITY 1
#define ROUND_ROBIN 2

// the states of a job
#define NOT_ARRIVED 0
#define READY 1
#define DOING_IO 2
#define FINISHED 3

// job data read from the file
int job_count = 0;
int job_id[MAX];
int priority[MAX];
int arrival_time[MAX];
int bursts[MAX][MAX];       // cpu, io, cpu, io, ... (even index = cpu, odd = io)
int burst_count[MAX];
int total_cpu_time[MAX];
int total_io_time[MAX];

// state of the simulation that is running
int state[MAX];
int current_burst[MAX];     // index of the burst the job is on
int remaining[MAX];         // time left in the current cpu burst
int io_end_time[MAX];
int ready_time[MAX];        // when the job last became ready
int slice_over[MAX];        // 1 = it is ready because its time slice ended
int finish_time[MAX];

// results of all three algorithms, for the comparison at the end
int all_waiting[3][MAX];
int all_turnaround[3][MAX];
double avg_waiting[3];
double avg_turnaround[3];


void read_jobs(char *filename)
{
    FILE *file = fopen(filename, "r");
    int number;

    if (file == NULL)
    {
        printf("cant open file %s\n", filename);
        exit(1);
    }

    // each job: id, priority, arrival time, then bursts until -1
    while (fscanf(file, "%d", &job_id[job_count]) == 1)
    {
        fscanf(file, "%d", &priority[job_count]);
        fscanf(file, "%d", &arrival_time[job_count]);

        burst_count[job_count] = 0;
        total_cpu_time[job_count] = 0;
        total_io_time[job_count] = 0;

        fscanf(file, "%d", &number);
        while (number != -1)
        {
            bursts[job_count][burst_count[job_count]] = number;

            if (burst_count[job_count] % 2 == 0)
                total_cpu_time[job_count] += number;
            else
                total_io_time[job_count] += number;

            burst_count[job_count]++;
            fscanf(file, "%d", &number);
        }
        job_count++;
    }

    fclose(file);
}


// jobs that have arrived, or finished their io, by this time become ready
void update_ready_jobs(int current_time)
{
    int i;
    for (i = 0; i < job_count; i++)
    {
        if (state[i] == NOT_ARRIVED && arrival_time[i] <= current_time)
        {
            state[i] = READY;
            ready_time[i] = arrival_time[i];
            slice_over[i] = 0;
        }
        if (state[i] == DOING_IO && io_end_time[i] <= current_time)
        {
            state[i] = READY;
            ready_time[i] = io_end_time[i];
            slice_over[i] = 0;
        }
    }
}


// is job a a better choice than job b?  (ties are broken by ready time, then job id)
int is_better(int a, int b, int algorithm)
{
    if (algorithm == PRIORITY && priority[a] != priority[b])
        return priority[a] < priority[b];

    if (ready_time[a] != ready_time[b])
        return ready_time[a] < ready_time[b];

    // a job whose slice just ended goes behind one that became ready at the same time
    if (slice_over[a] != slice_over[b])
        return slice_over[a] < slice_over[b];

    return job_id[a] < job_id[b];
}


// picks the ready job that gets the cpu, returns -1 if no job is ready
int pick_job(int algorithm)
{
    int i, chosen = -1;
    for (i = 0; i < job_count; i++)
    {
        if (state[i] != READY)
            continue;
        if (chosen == -1 || is_better(i, chosen, algorithm))
            chosen = i;
    }
    return chosen;
}


// the cpu is idle: find the next time something happens (an arrival or an io end)
int next_event_time()
{
    int i, next = -1;
    for (i = 0; i < job_count; i++)
    {
        if (state[i] == NOT_ARRIVED && (next == -1 || arrival_time[i] < next))
            next = arrival_time[i];
        if (state[i] == DOING_IO && (next == -1 || io_end_time[i] < next))
            next = io_end_time[i];
    }
    return next;
}


void simulate(int algorithm)
{
    int i, chosen, run_time;
    int current_time = 0;
    int done = 0;
    int turnaround, waiting;
    double sum_waiting = 0, sum_turnaround = 0;

    for (i = 0; i < job_count; i++)
    {
        state[i] = NOT_ARRIVED;
        current_burst[i] = 0;
        remaining[i] = bursts[i][0];
    }

    while (done < job_count)
    {
        update_ready_jobs(current_time);
        chosen = pick_job(algorithm);

        // nobody is ready: jump the clock forward
        if (chosen == -1)
        {
            current_time = next_event_time();
            continue;
        }

        // FCFS and priority run the whole burst, round robin runs one slice at most
        run_time = remaining[chosen];
        if (algorithm == ROUND_ROBIN && run_time > SLICE)
            run_time = SLICE;

        current_time += run_time;
        remaining[chosen] -= run_time;

        // jobs that became ready while it ran get in the queue before it
        update_ready_jobs(current_time);

        if (remaining[chosen] > 0)
        {
            // slice over, goes to the back of the queue
            ready_time[chosen] = current_time;
            slice_over[chosen] = 1;
        }
        else if (current_burst[chosen] + 1 >= burst_count[chosen])
        {
            // that was the last cpu burst
            state[chosen] = FINISHED;
            finish_time[chosen] = current_time;
            done++;
        }
        else
        {
            // go for io, then the next cpu burst
            state[chosen] = DOING_IO;
            io_end_time[chosen] = current_time + bursts[chosen][current_burst[chosen] + 1];
            current_burst[chosen] += 2;
            if (current_burst[chosen] < burst_count[chosen])
                remaining[chosen] = bursts[chosen][current_burst[chosen]];
        }
    }

    // print the table: waiting = turnaround - cpu time - io time
    if (algorithm == FCFS)
        printf("\n===== FCFS =====\n");
    else if (algorithm == PRIORITY)
        printf("\n===== Non-preemptive Priority =====\n");
    else
        printf("\n===== Round Robin (time slice 16) =====\n");

    printf("Job  Pri  Arrival  Finish  Waiting  Turnaround\n");

    for (i = 0; i < job_count; i++)
    {
        turnaround = finish_time[i] - arrival_time[i];
        waiting = turnaround - total_cpu_time[i] - total_io_time[i];

        all_waiting[algorithm][i] = waiting;
        all_turnaround[algorithm][i] = turnaround;
        sum_waiting += waiting;
        sum_turnaround += turnaround;

        printf("%-4d %-4d %-8d %-7d %-8d %-8d\n",
               job_id[i], priority[i], arrival_time[i], finish_time[i], waiting, turnaround);
    }

    avg_waiting[algorithm] = sum_waiting / job_count;
    avg_turnaround[algorithm] = sum_turnaround / job_count;
    printf("Average waiting time = %.2f\n", avg_waiting[algorithm]);
    printf("Average turnaround time = %.2f\n", avg_turnaround[algorithm]);
}


int main(int argc, char *argv[])
{
    int i;

    if (argc < 2)
    {
        printf("usage: ./scheduler_q4 jobs.txt\n");
        return 0;
    }

    read_jobs(argv[1]);
    printf("read %d jobs\n", job_count);

    simulate(FCFS);
    simulate(PRIORITY);
    simulate(ROUND_ROBIN);

    printf("\n===== Comparison of each process =====\n");
    printf("        ----- Waiting time -----   --- Turnaround time ---\n");
    printf("Job     FCFS   Priority   RR        FCFS   Priority   RR\n");
    for (i = 0; i < job_count; i++)
    {
        printf("%-7d %-6d %-10d %-9d %-6d %-10d %-6d\n", job_id[i],
               all_waiting[FCFS][i], all_waiting[PRIORITY][i], all_waiting[ROUND_ROBIN][i],
               all_turnaround[FCFS][i], all_turnaround[PRIORITY][i], all_turnaround[ROUND_ROBIN][i]);
    }

    printf("\n===== Comparison of averages =====\n");
    printf("Algorithm                   Avg Wait   Avg Turnaround\n");
    printf("FCFS                        %-10.2f %-10.2f\n", avg_waiting[FCFS], avg_turnaround[FCFS]);
    printf("Non-preemptive Priority     %-10.2f %-10.2f\n", avg_waiting[PRIORITY], avg_turnaround[PRIORITY]);
    printf("Round Robin (slice 16)      %-10.2f %-10.2f\n", avg_waiting[ROUND_ROBIN], avg_turnaround[ROUND_ROBIN]);

    return 0;
}
