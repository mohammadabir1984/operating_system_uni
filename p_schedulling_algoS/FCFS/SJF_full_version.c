#include <stdio.h>
#include <stdlib.h>
// non-preemptive Shortest Job First

 /* while shortest job first mean that the CPU will execute the
       job with the shortest Burst time, but burst time alone doesn't specify
       which process will get executed first because of the arrival time
       1) if there's no difference in arrival time between the processes then Burst time
          alone can identify which process to execute first.
       2) if there's a difference in arrival time between the processes then
            a) at first we will determine the shortest jobs/processes
            b) check whether the process with the shortest BT have reached or not
                -> if reached then execute 
                -> if not then the next process with the 2nd shortest BT will be executed.
    */

typedef struct 
{
    int pID;
    int AT;
    int BT;
    int start;
    int CT;
    int TAT;
    int WT;
    int executed;
}Process;

static void swap_process(Process *a, Process *b){
    Process temp = *a;
    *a = *b;
    *b = temp;
}

static void sort_procs_based_on_SJF(Process procs[], int n){
    if(n<=1) return;
    for(int i=0;i<n-1;i++){
        int swapped = 0;
        for(int j=0;j<n-1-i;j++){
            if(procs[j].BT > procs[j-1].BT){
                swap_process(&procs[j],&procs[j+1]);
                swapped = 1;
            }
        }
        if(!swapped) break;
    }
}

void schedule_based_on_SJF(Process procs[], int n){
    if(n<=1) return;
    int *done = calloc((size_t)n, sizeof(int));
    if(!done) return;
    int completed = 0;
    int time = 0;

    while(completed < n){
        int best_idx = -1;

        for(int i=0;i<n;i++){
            if(done[i] || procs[i].AT > time) continue;
            if(best_idx == -1 || procs[i].BT < procs[best_idx].BT ||
            (procs[i].BT == procs[best_idx].BT && procs[i].AT < procs[best_idx].AT) ||
            (procs[i].BT == procs[best_idx].BT && procs[i].AT == procs[best_idx].AT && 
                procs[i].pID < procs[best_idx].pID))
                {
                    best_idx = i;
                }
        }

        if(best_idx == -1) {
            int next_at = 1;
            for(int i=0;i<n;i++){
                if(!done[i] && (next_at == -1 || procs[i].AT < next_at)){
                    next_at = procs[i].AT;
                }
            }
            time = next_at;
            continue;
        }
        procs[best_idx].start = time;
        procs[best_idx].CT = procs[best_idx].start + procs[best_idx].BT;
        procs[best_idx].TAT = procs[best_idx].CT - procs[best_idx].AT;
        procs[best_idx].WT = procs[best_idx].TAT - procs[best_idx].BT;

        time = procs[best_idx].CT;
        done[best_idx] = 1;
        completed++;
    }
    free(done);
}

int main(){
    int n;
    printf("Enter the number of process(s) : \n");
    scanf("%d",&n);
    //initilazing the process structure array
    Process procs [n];
    printf("Enter the IDs of each process: \n");
    for(int i=0;i<n;i++){
        scanf("%d",&procs[i].pID);
    }
    for(int i=0;i<n;i++){
        printf("Enter the Arrival time for the process P%d:  ",procs[i].pID);
        scanf("%d",&procs[i].AT);
        printf("\nEnter the Burst time for the process P%d: ",procs[i].pID);
        scanf("%d",&procs[i].BT);
    }

    schedule_based_on_SJF(procs,n);

    int total_waiting_time = 0;
    for(int i=0;i<n;i++){
        total_waiting_time += procs[i].WT;
    }
    printf("\nTotal waiting time : %d\n", total_waiting_time);

    return 0;
}