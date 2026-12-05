#include <stdio.h>

typedef struct {
    int pID;
    int AT;
    int BT;
    int CT;
    int WT;
    int TAT;
    int start;
}process;

static void  swap_process(process *a, process *b){
    process temp = *a;
    *a = *b;
    *b = temp;
}

static void sort_procs_based_on_AT(process procs[], int n){
    if(n<=1) return;
    for(int i=0;i<n-1;i++){
        int swapped = 0;
        for(int j=0;j<n-1-i;j++){
            int should_jump = (procs[j].AT > procs[j].AT)|| (procs[j].AT == procs[j + 1].AT && procs[j].pID > procs[j + 1].pID);
            //checks if which one has the less arrival time, and if they are equal then using the pID we will sort
            if(should_jump) {
                swap_process(&procs[j], &procs[j+1]);
                swapped=1;
            }
        }
        if(!swapped) break;
    }
}

void schedule_fcfs(process procs[],int n){
    if(n<=1) return;
    sort_procs_based_on_AT(procs,n);
    int time = 0;
    for(int i=0;i<n;i++){
        if(time< procs[i].AT){
            time = procs[i].AT;
        }  
        procs[i].start = time;
        procs[i].CT = procs[i].start + procs[i].BT;
        procs[i].TAT = procs[i].CT - procs[i].AT;
        procs[i].WT = procs[i].TAT - procs[i].BT;
        time = procs[i].CT;
    }
}



int main(){
    int n;
    printf("Enter the number of process(s) : \n");
    scanf("%d",&n);
    //initilazing the process structure array
    process procs [n];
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
    schedule_fcfs(procs,n);
    int total_waiting_time = 0;
    for(int i=0;i<n;i++){
        total_waiting_time += procs[i].WT;
    }
    printf("\nTotal waiting time : %d\n", total_waiting_time);
    return 0;
}