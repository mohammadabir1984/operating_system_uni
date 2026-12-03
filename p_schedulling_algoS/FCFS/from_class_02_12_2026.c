#include <stdio.h>

// fast come fast serve alorithm to find  the total waiting time and the average waiting time
// for this approach there's no difference in Arrival time for each of the process.
// so the 
int main(){
    int n;
    printf("Enter the number of process(S): \n");
    scanf("%d",&n);

    int pID[n]; // for taking the process IDS in order
    printf("Enter the process ID(s): \n");
    for(int i=0;i<n;i++){
        scanf("%d",&pID[i]);
    }

    int bt[n],wt[n];
    //taking inputs for burst time
    for(int i=0;i<n;i++){
        printf("Enter the burst time for process P%d:\n", pID[i]);
        scanf("%d",&bt[i]);
    }
    int total_wt=0;
    wt[0]=0;
    //counting the total waiting time
    for(int i=1;i<n;i++){
        wt[i] = bt[i-1] + wt[i-1];
        total_wt += wt[i];
    }
    printf("Total waiting time: %d \n", total_wt);
    printf("Average waiting time: %.2f\n", ((float)total_wt/n));
    


    return 0;
}