#include <bits/stdc++.h>
#include "Graph1.h"
using namespace std;

struct Node{
    int ID;
    int availableGPU;
    int occupiedGPU;
    bool operator==(const Node& other) const{
        return ID==other.ID;
    }
    Node(){occupiedGPU=0;ID=-1;availableGPU=0;}
};

struct Edge{
    int v1id;
    int v2id;
    int cost;
    int bandwidth;
};

struct Task{
    int ID;
    int startNodeid;
    int endNodeid;
    int demand;
};

bool dfs(vector<Task>& tasks,vector<Node>& nodes,vector<Node*>& nodeptr,vector<int>& taskid,int k,int tasksize){
    if(k==tasksize) return true;
    int curtaskid=taskid[k];
    int need=tasks[curtaskid].demand;
    for(auto x:nodeptr){
        if((*x).availableGPU-(*x).occupiedGPU>=need){
            (*x).occupiedGPU+=need;
            tasks[curtaskid].endNodeid=(*x).ID;
            if(dfs(tasks,nodes,nodeptr,taskid,k+1,tasksize)) return true;
            (*x).occupiedGPU-=need;
            tasks[curtaskid].endNodeid=tasks[curtaskid].startNodeid;
        }
    }
    return false;
}

bool simple_optimization(Graph<Node,Edge>& network,vector<Node>& nodes,vector<Task>& tasks,vector<int>& isfull,vector<int>& fullver,vector<int>& nofullver,vector<vector<int>>& taskdis,vector<vector<Node*>>& connection_node,vector<vector<int>>& connection_task){
    int n=connection_node.size();
    for(int cur_connection=0;cur_connection<n;cur_connection++){
        //对每个连通分量进行分配
        vector<Node*> nodeptr=connection_node[cur_connection];
        vector<int> taskid=connection_task[cur_connection];
        int tasksize=taskid.size();
        if(!dfs(tasks,nodes,nodeptr,taskid,0,tasksize)) return false;
    }
    return true;
}

int main(){
    int N,M,T;
   cin>>N>>M>>T;
    Graphmtx<Node,Edge> network(N);
    vector<Node> nodes(N);
    int d;
    for(int i=0;i<N;i++){
        cin>>d>>nodes[d-1].availableGPU;
        nodes[d-1].ID=d-1;
        network.insertVertice(nodes[d-1]);
    }
    Edge Toinsert;
    int a,b;
    for(int i=0;i<M;i++){
        cin>>a>>b>>Toinsert.cost>>Toinsert.bandwidth;
        Toinsert.v1id=a-1;
        Toinsert.v2id=b-1;
        network.insertEdgeByID(Toinsert.v1id, Toinsert.v2id, Toinsert);
    }
    vector<Task> tasks(T);
    vector<int> isfull(N,0);//维护isfull[i]表示ID为i的节点是否占满
    vector<int> fullver;//存放满了的节点的id
    vector<int> nofullver;//没满的节点
    vector<vector<int>> taskdistr(N);//存放每个节点当前面对的任务
    network.computeConnect();
    vector<vector<Node*>> connection_node=network.getConnection();
    vector<vector<int>> connection_task(connection_node.size()); 
    int c;
    for(int i=0;i<T;i++){
        cin>>tasks[i].ID>>c>>tasks[i].demand;
        tasks[i].startNodeid=c-1;
        tasks[i].ID--;
        tasks[i].endNodeid=c-1;
        //对应节点的负载增加

        //给对应节点分配任务
        taskdistr[tasks[i].startNodeid].push_back(tasks[i].ID);
        if(nodes[tasks[i].startNodeid].occupiedGPU>nodes[tasks[i].startNodeid].availableGPU){
            isfull[tasks[i].startNodeid]=1;
        }
    }
    for(int i=0;i<connection_node.size();i++){
        for(auto x:connection_node[i]){
            for(auto taskid:taskdistr[(*x).ID]){
                connection_task[i].push_back(taskid);
            }
        }
    }
    for(int i=0;i<N;i++){
        if(isfull[i]) fullver.push_back(i);
        else nofullver.push_back(i);
    }

    if(simple_optimization(network, nodes, tasks,isfull,fullver,nofullver,taskdistr,connection_node,connection_task)){
        cout<<"可以优化："<<endl;
        for(int i=0;i<T;i++){
            cout<<tasks[i].ID+1<<" "<<tasks[i].startNodeid+1<<" "<<tasks[i].endNodeid+1<<endl;
        }
        for(int i=0;i<N;i++){
            cout<<nodes[i].ID+1<<" "<<nodes[i].occupiedGPU<<endl;
        }
    }
    else cout<<"该任务不可优化"<<endl;



}

