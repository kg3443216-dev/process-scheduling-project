#include<iostream>
#include<climits>
using namespace std;
int main(){
int n , choice;

cout<<"1. FCFS \n 2. SJF \n 3. Priority\n ";
cout<<" Enter the choice: ";
cin>>choice;

cout<< "Enter the number of process : ";
cin>>n;

int at[n], bt[n], wt[n], ct[n], tat[n],pid[n] , pr[n];
 int i ,  j;



// input the at and bt
for( i = 0 ; i< n ; i++){
   pid[i] = i + 1;
cout<< " Process " << i+1 << "\nArrival time  :";
cin>>at[i];
cout<< " Brust time : ";
cin>>bt[i];

if(choice==3){
            cout<<"Priority (smaller number = higher priority): ";
            cin>>pr[i];
}
}


// -------------------------------------------------------FCFS SORTING------------------------------------------------------------------------------
if(choice==1)
for(i= 0 ; i < n ; i++){
  for(j = i+1; j < n ; j++){
    if(at[i] > at[j]){
      swap(at[i],at[j]);
      swap(bt[i],bt[j]);
      swap(pid[i],pid[j]);
    }
  }
  int start_time = 0 ;                   // Start time means that the time cpu starts 
  for(i = 0 ; i < n ; i++){
    if(start_time < at[i])               // if cpu time is less than arrival time then 
    start_time = at[i];                  // make start time equal to the arrival time
    ct[i] = start_time + bt[i];          //calculation of completion time
    start_time = ct[i];                   //then make cpu time euqal to the completion time
  }
}



//--------------------------------------------------SJF ( NON - PREEMPTIVE )----------------------------------------------------------------------
if(choice==2) {
  int completed = 0 , start_time = 0 ;                      //complete=counts how many process finished. Start_Time = current cpu time starts at zero
  bool visited[n] = {false};                               //false =  process not executed yet. true = process already completed.
  while(completed < n){                                    //min_bt = stores smallest burst time found so far. // min_index = stores index of shortest job.
    int min_bt = 9999 , min_index = -1 ;                   // -1 = means no process selected yet.

    for( i = 0 ; i< n; i++){                                     //at[i]< start_time. means process must have arrived. cpu cannot execute a process that hasnot arrived yet.
      if(at[i]<= start_time && !visited[i] && bt[i] < min_bt){    // !visited[i] means process must not be completed already.//bt[i]<min_bt means among available process, choose one with shortest burst time.
        min_bt = bt[i];
        min_index= i;
      }
    }
    if(min_index == -1){
      start_time ++ ;
    }
    else{
      start_time+= bt[min_index];                               //start_time+=bt[min_index] means process runs completely (non-preemptive) cpu time increases by burst time.
      ct[min_index]=start_time;                                 //ct[min_index]=time means completion time = current time after finishing.
      visited[min_index]= true;                                 //visited[min_index] = true means mark process as completed
      completed++;                                              //completed++ means increases completed counter.
    }
  }
}


//---------------------------------------------------PRIORTIY( NON PREEMPTIVE)-----------------------------------------------------------------
 
   if(choice==3){
        int completed = 0, time = 0;
        bool visited[n] = {false};

        while(completed < n){
            int highest_priority = INT_MAX; // this line means we assume priority is very large at start because we want to find the smallest priority number.
            int index = -1;

            for(int i=0;i<n;i++){
                if(at[i] <= time && !visited[i] && pr[i] < highest_priority){ // pr[i]<highest_priority means among available processes choose the one with smallest priority value.
                    highest_priority = pr[i];
                    index = i;
                }
            }

            if(index == -1){
                time++;
            } else {
                time += bt[index];
                ct[index] = time;
                visited[index] = true;
                completed++;
            }
        }
    }


   


//-------------------------------------------------------------calculate tat and wt-------------------------------------------------------------------

for(i = 0 ; i < n ; i++){
  tat[i] = ct[i] - at[i];
  wt[i] = tat[i] - bt[i];
}




//------------------------------------------------------Gantt Chart---------------------------------------------------------------------------------

 cout<<"\n\nGantt Chart:\n";
                                   // ct = start time + burts time so, start time = ct-bt
    int start_time[n];
    start_time[0] = ct[0] - bt[0];

    for(int i=1;i<n;i++){
        start_time[i] = ct[i] - bt[i];
    }

    // Upper bar
    cout<<" ";
    for(int i=0;i<n;i++)
        cout<<"--------";
    cout<<"\n|";

    for(int i=0;i<n;i++)
        cout<<"   P"<<pid[i]<<"   |";  // pid[i] means it ensure correct process number after sorting

    cout<<"\n ";
    for(int i=0;i<n;i++)
        cout<<"--------";

    // Time line
    cout<<"\n";
    for(int i=0;i<n;i++)
        cout<<start_time[i]<<"\t";
    cout<<ct[n-1];             //ct[n-1] means the last process completion time is the final ending time of the cpu execution.


//-------------------------------------------------------calculation of total tat and wt---------------------------------------------------------------------
float atat = 0 , awt = 0;
for( i = 0 ; i < n ; i ++){
  atat = atat + tat[i];
  awt = awt + wt[i];
}


//---------------------------------------------------------average of calculation-------------------------------------------------------------------

atat = atat/ n ;
awt = awt / n ;




//--------------------------------------------------------------------Display the table------------------------------------------------------------

cout<<" \np\tat\tbt\tct\ttat\t\twt\n";
for(i = 0 ; i < n ; i++){
  cout<<"p"<< i +1 << "\t"
      <<at[i]<<"\t"
      <<bt[i]<<"\t"
      <<ct[i]<<"\t"
      <<tat[i]<<"\t\t"
      <<wt[i]<<endl;
}
  cout<< " Average tat = " << atat << endl;
  cout<< " Average wt = " << awt << endl;
 


}
