#include <stdio.h>
typedef struct {
    int pID;
    int AT;
    int BT;
    int CT;
    int WT;
    int TAT;
}process;

static void  swap_process(process *a, process *b){
    process temp = *a;
    *a = *b;
    *b = temp;
}

static void sort_fcfs_order(process procs[], int n){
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
    sort_fcfs_order(procs,n);
    int time = 0;
    
}



int main(){
    return 0;
}