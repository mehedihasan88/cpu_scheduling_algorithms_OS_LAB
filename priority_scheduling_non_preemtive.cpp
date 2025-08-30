#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
int numberOfProcess;
string grantChart;
vector <int> brust,priority,arrival,waitingTime,turnAroundTime;
vector <pii> v;
string caption[]= {"process no ","brust time ","priority ","arrival ","turn around time","waiting time"};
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
        cout<<"Enter brust , priority and arrival of process-"<<i<<" ";
        cin>>brust[i]>>priority[i]>>arrival[i];
        v.push_back({arrival[i],i});
    }
}
string itos(int t)
{
    if(t==0) return "0";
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
    cout<<"Grant Chart for Priority Scheduling (nonpreemtive) algorithm :"<<endl;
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
    cout<<"Average waiting time for Priority Scheduling (non-preemtive) algorithm : "<<endl;
    cout<<"-----------------------------------------------"<<endl;
    for(int i=0; i<numberOfProcess; i++)
        sum+=waitingTime[i];
    cout<<(double)sum/numberOfProcess<<endl;
}
void simulation()
{
    sort(v.begin(),v.end());
    int current_time=0;
    multiset <pair<int,int>>pq;
    printTime(current_time);
    int remaining=numberOfProcess;
    int e=0;
    int t=0;
    while(remaining)
    {
        while(e<v.size() and v[e].first<=t)
        {
            pq.insert({-priority[v[e].second],v[e].second});
            e++;
        }
        if(pq.size())
        {
            int id=pq.begin()->second;

            int st=max(current_time,arrival[id]);
            int en=st+brust[id];
            if(st!=current_time)
            {
                printIdle();    /* 5 4 1 0 3 2 0 7 1 6 4 3 11 2 2 12 */
                printTime(st);
                current_time=st;
            }
            printProcess(id);
            turnAroundTime[id]=en-arrival[id];
            waitingTime[id]=turnAroundTime[id]-brust[id];
            remaining--;
            printTime(en);
            current_time=en;
            pq.erase(pq.begin());
            t=en-1;
        }
        t++;
    }
    cout<<endl;
    cout<<endl;
    cout<<"-----------------------------------------------"<<endl;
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
