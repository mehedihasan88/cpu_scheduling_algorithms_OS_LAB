#include<bits/stdc++.h>
using namespace std;
#define int long long
const int MAXTIME = 1000000;
#define pii pair<int,int>
int numberOfProcess;
vector <int> brust,priority,arrival,waitingTime,turnAroundTime;
string caption[]= {"process no ","brust time ","priority ","arrival ","turn around time","waiting time"};
string grantChart;
vector <pii> v;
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
        cout<<"Enter brust , priority and arrival of process-"<<i+1<<" : ";
        cin>>brust[i]>>priority[i]>>arrival[i];
        v.push_back({arrival[i],i});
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
    grantChart+="|"+itos(t)+"|";
}
void printProcess(int n)
{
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
    cout<<"Grant Chart for FCFS algorithm :"<<endl;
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
                printspace(caption[i].size()-(int)log10(i+1));
            }
            else if(j==1)

            {
                cout<<brust[i];
                printspace(caption[j].size()-(int)log10(brust[i]));
            }
            else if(j==2)
            {
                cout<<priority[i];
                printspace(caption[j].size()-(int)log10(priority[i]));
            }
            else if(j==3)
            {
                cout<<arrival[i];
                printspace(caption[j].size()-(int)log10(arrival[i]));
            }
            else if(j==4)
            {
                cout<<turnAroundTime[i];
                printspace(caption[j].size()-(int)log10(turnAroundTime[i]));
            }
            else
            {
                cout<<waitingTime[i];
                printspace(caption[j].size()-(int)log10(waitingTime[i]));
            }
        }
        cout<<endl;
    }
    cout<<endl<<endl;
    int sum=0;
    cout<<"Average waiting time for FCFS algorithm : "<<endl;
    cout<<"-----------------------------------------------"<<endl;
    for(int i=0; i<numberOfProcess; i++)
        sum+=waitingTime[i];
    cout<<(double)sum/numberOfProcess<<endl;
}
void simulation()
{
    sort(v.begin(),v.end());
    int current_time=0;
    printTime(current_time);
    for(int i=0; i<v.size(); i++)
    {
        int id=v[i].second;
        int st=max(v[i].first,current_time);
        int en=st+brust[id];
        if(st>current_time)
        {
            printIdle();
            printTime(st);
            current_time=st;
        }
        {
            printProcess(id);
            printTime(en);
            waitingTime[id]=en-arrival[id]-brust[id];
            turnAroundTime[id]=en-arrival[id];
            current_time=en;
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

