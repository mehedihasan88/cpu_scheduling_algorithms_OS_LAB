#include<bits/stdc++.h>
using namespace std;
#define MAX 1000*1000
#define MAXTIME 1000*1000
vector <int> PID(MAX),PT(MAX),AT(MAX),BT(MAX),WT(MAX),TAT(MAX),CT(MAX);
vector <int> V;
int numberOfProcess;
vector <int> processOnTime[MAX];
string grantChart;
vector <multiset <pair<int,pair<int,int>>>> readyQatTime;
double averageWaitingTime,averageTurnAroundTime;
void input()
{
    cout<<"Enter Number of Process : ";cin>>numberOfProcess;
    for(int i=0;i<numberOfProcess;i++)
    {
        cout<<"Enter process id,type,arrival time,brust time of process number - "<<i+1<<": "<<endl;
        int id;cin>>id;
        string type;cin>>type;
        if(type=="up") PT[id]=1;
        else if(type=="sp") PT[id]=0;
        cin>>AT[id]>>BT[id];
        V.push_back(id);
        processOnTime[AT[id]].push_back(id);
    }
}
void addCurrentTimeToGrantChart(int t)
{
    grantChart+="|"+to_string(t)+"|";
}
void addProcessToGrantChart(int id)
{
    grantChart+="__(P"+to_string(id)+")__";
}
void addIdleToGrantChart()
{
    grantChart+="_(CPU IS IDLE)_";
}
void output()
{
    cout<<"--------------------------"<<endl;
    cout<<"       Data for SRTF     "<<endl;
    cout<<"--------------------------"<<endl<<endl;
    cout<<"Grant Chart"<<endl;
    cout<<"-----------"<<endl;
    cout<<grantChart<<endl<<endl;
    cout<<"Process Information in Tabular Format"<<endl;
    cout<<"---------------------------------"<<endl;
    cout<<"Process ID | Process Type | Arival Time | Brust Time | Completion Time | Turn Around Time | Waiting Time"<<endl;
    cout<<"---------------------------------------------------------------------------------------------------------"<<endl;
    averageTurnAroundTime=0,averageWaitingTime=0;
    for(int i=0;i<numberOfProcess;i++)
    {
        int id=V[i];string type= PT[id]==1 ? "up" : "sp";
        cout<<id<<"             "<<type<<"                "<<AT[id]<<"             "<<BT[i]<<"           "<< CT[id]<<"                "<<TAT[id]<<"                   "<<WT[id]<<endl;
        cout<<"--------------------------------------------------------------------------------------------------------"<<endl;
        averageTurnAroundTime+= TAT[id];
        averageWaitingTime+= WT[id];
    }
    cout<<endl;
    cout<<"Different States of ready queue "<<endl;
    cout<<"--------------------------------"<<endl;
    for(int i=0;i<readyQatTime.size();i++)
    {
        cout<<"At time "<<i<<" : ";
        for(auto it : readyQatTime[i])
        {
            cout<<it.second.second<<" ";
        }
        cout<<endl;
    }
    cout<<"Average Waiting Time : "<<averageWaitingTime/numberOfProcess<<endl;
    cout<<"--------------------------------"<<endl;
    cout<<"Average Turn Around Time : "<<averageTurnAroundTime/numberOfProcess<<endl;
    cout<<"--------------------------------"<<endl;
}
void SRTF()
{
    int currentProcess=-1,idle=0,remaining=numberOfProcess;
    multiset <pair<int,pair<int,int>>> readyQ;
    vector <int> B=BT;
    addCurrentTimeToGrantChart(0);
    for(int t=0;t<MAXTIME and remaining;t++)
    {
        for(int i=0;i<processOnTime[t].size();i++) readyQ.insert({PT[processOnTime[t][i]],{B[processOnTime[t][i]],processOnTime[t][i]}});
        readyQatTime.push_back(readyQ);
        if(currentProcess!=-1)
        {
            if(B[currentProcess]==0)
            {
                addCurrentTimeToGrantChart(t);
                CT[currentProcess]=t;
                TAT[currentProcess]=CT[currentProcess]-AT[currentProcess];
                WT[currentProcess]=TAT[currentProcess]-BT[currentProcess];
                currentProcess=-1;
                remaining--;
                if(remaining==0) break;
            }
        }
        else if(t!=0)
        {
            idle++;
        }
        if(readyQ.size())
        {
            auto it=readyQ.begin();
            int id=it->second.second;
            B[id]--;
            if(B[id]>0)
            {
                readyQ.insert({PT[id],{B[id],id}});
            }
            readyQ.erase(it);
            if(currentProcess!=id and t!=0)
            {
                addCurrentTimeToGrantChart(t);
                addProcessToGrantChart(id);
            }
            currentProcess=id;
            if(idle>0)
            {
                addIdleToGrantChart();
                addCurrentTimeToGrantChart(t);
                idle=0;
            }
        }
        else
        {
            idle++;
        }
    }
}
int main()
{
    input();
    SRTF();
    output();
}
/*
10
1 up 8 2
20 up 3 4
3 up 7 6
4 up 10 3
5 up 2 1
6 up 3 1
8 sp 2 2
7 sp 2 2
2 sp 3 3
9 sp 3 4
*/
