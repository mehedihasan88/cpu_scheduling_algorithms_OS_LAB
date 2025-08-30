#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXTIME = 1000000;
#define pii pair<int,int>
int numberOfProcess;
vector <int> brust,priority,arrival,waitingTime,turnAroundTime;
string caption[]= {"process no ","brusttime ","priority ","arrival ","turn around time","waiting time"};
string grantChart;
vector <int> ttime[MAXTIME];
void resizeAll()
{
    brust.resize(numberOfProcess);
    priority.resize(numberOfProcess);
    arrival.resize(numberOfProcess);
    waitingTime.resize(numberOfProcess);
    turnAroundTime.resize(numberOfProcess);
}
void input()
{
    cout<<"Enter number of processes : ";
    cin>>numberOfProcess;
    resizeAll();
    for(int i=0; i<numberOfProcess; i++)
    {
        cout<<"Enter brust , priority and arrival of process-"<<i+1<<": ";
        cin>>brust[i]>>priority[i]>>arrival[i];
        ttime[arrival[i]].push_back(i);
    }
}
string itos(int t)
{
    if(t==0)
        return "0";
    string s="";
    while(t)
    {
        s+=('0'+t%10);
        t=t/10;
    }
    reverse(s.begin(),s.end());
    return s;
}
void printTime(int t)
{
// cout<<"|"<<t<<"|";
    grantChart+="|"+itos(t)+"|";
}
void printProcess(int n)
{
// cout<<"__(P"<<n+1<<")__";
    grantChart+="__(P"+itos(n+1)+")__";
}
void printIdle()
{
    grantChart+="__(IDLE)__";
}
void printspace(int n)
{
    cout<<"\t\t";
}
void printData()
{
    cout<<endl;
    cout<<"\t\t\t-------------"<<endl;
    cout<<"\t\t\tDATA ANALYSIS"<<endl;
    cout<<"\t\t\t-------------"<<endl<<endl;
    cout<<"Grant Chart for Priority Scheduling (preemtive) algorithm:"<<endl;
        cout<<"-----------------------------------------------"<<endl;
    cout<<grantChart<<endl<<endl<<endl;
    cout<<"List of turn around time and waiting time"<<endl;
    cout<<"-----------------------------------------------"<<endl;
    for(int i=0; i<6; i++)
    {
        cout<<caption[i]<<"|";
    }
    cout<<endl;
    for(int i=0; i<numberOfProcess; i++)
    {
        for(int j=0; j<6; j++)
        {
            if(j==0)
            {
                cout<<i+1;
                printspace(caption[i].size()-
                           (int)log10(i+1));
            }
            else if(j==1)
            {
                cout<<brust[i];
                printspace(caption[j].size()-(int)log10(brust[i]));
            }
            else if(j==2)
            {
                cout<<priority[i];
                printspace(caption[j].size()-
                           (int)log10(priority[i]));
            }
            else if(j==3)
            {
                cout<<arrival[i];
                printspace(caption[j].size()-
                           (int)log10(arrival[i]));
            }
            else if(j==4)
            {
                cout<<turnAroundTime[i];
                printspace(caption[j].size()-
                           (int)log10(turnAroundTime[i]));
            }
            else
            {
                cout<<waitingTime[i];
                printspace(caption[j].size()-
                           (int)log10(waitingTime[i]));
            }
        }
        cout<<endl;
    }
    cout<<endl<<endl;
    int sum=0;
    cout<<"Average waiting time for Priority Scheduling (preemtive)algorithm : "<<endl;
        cout<<"-----------------------------------------------"<<endl;
    for(int i=0; i<numberOfProcess; i++)
        sum+=waitingTime[i];
    cout<<(double)sum/numberOfProcess<<endl;
}
void simulation()
{
    multiset <pair<int,int>>ms;
    int current_process=-
                        1,remaining=numberOfProcess,idlefor=0,lastTimePrinted=-1;
    vector <int> B;
    B=brust;
    printTime(0);
    for(int t=0; t<MAXTIME and remaining; t++)
    {
        for(int j=0; j<ttime[t].size(); j++)
            ms.insert({-
                       priority[ttime[t][j]],ttime[t][j]
                      });
        if(current_process!=-1)
        {
            B[current_process]--;
            if(B[current_process]==0)
            {
                ms.erase(ms.find({-priority[current_process],current_process}));
                if(t!=lastTimePrinted)
                {
                    printTime(t);
                    lastTimePrinted=t;
                }
                remaining--;
                waitingTime[current_process]=t-arrival[current_process]-brust[current_process];
                turnAroundTime[current_process]=t-arrival[current_process];
                current_process=-1;
                if(remaining==0)
                    break;
            }
        }
        else if(t!=0)
        {
            idlefor++;
        }
        if(ms.size() and remaining)
        {
            int id=ms.begin()->second;
            if(id!=current_process)
            {
                if(idlefor!=0)
                {
                    printIdle();
                    idlefor=0;
                }
                if(t!=lastTimePrinted)
                {
                    printTime(t);
                    lastTimePrinted=t;
                }
                printProcess(id);
                current_process=id;
            }
        }
    }
}
int32_t main()
{
    input();
    simulation();
    printData();
    return 0;
}
/*
6
2 4 3
11 2 11
8 3 22
9 2 15
11 3 12
6 1 27
*/
