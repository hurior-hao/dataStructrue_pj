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
    int path_cost;
    int bandwidth;
};

struct Task{
    int ID;
    int startNodeid;
    int endNodeid;
    int demand;
};

bool dfs(vector<Task>& tasks,vector<Node>& nodes,vector<Node*>& nodeptr,vector<int>& taskid,int k,int tasksize,vector<vector<long long>> dist,int& allcost,vector<int>& taskcost){//k表示当前处理到该连通分量中的第几个任务(0-based)
    if(k==tasksize) return true;
    int curtaskid=taskid[k];
    int need=tasks[curtaskid].demand;
    sort(nodeptr.begin(),nodeptr.end(),[&](Node* n1,Node* n2){
        return dist[tasks[curtaskid].startNodeid][n1->ID]<dist[tasks[curtaskid].startNodeid][n2->ID];
    });
    for(auto x:nodeptr){
        if((*x).availableGPU-(*x).occupiedGPU>=need){
            allcost+=tasks[curtaskid].demand*dist[tasks[curtaskid].startNodeid][(*x).ID];
            (*x).occupiedGPU+=need;
            tasks[curtaskid].endNodeid=(*x).ID;
            taskcost[curtaskid]+=tasks[curtaskid].demand*dist[tasks[curtaskid].startNodeid][(*x).ID];
            if(dfs(tasks,nodes,nodeptr,taskid,k+1,tasksize,dist,allcost,taskcost)) return true;
            //这种情况下无解，于是回溯
            taskcost[curtaskid]-=tasks[curtaskid].demand*dist[tasks[curtaskid].startNodeid][(*x).ID];
            (*x).occupiedGPU-=need;
            tasks[curtaskid].endNodeid=-1;
            allcost-=tasks[curtaskid].demand*dist[tasks[curtaskid].startNodeid][(*x).ID];
        }
    }
    //均无解
    return false;
}

bool simple_optimization(Graph<Node,Edge>& network,vector<Node>& nodes,vector<Task>& tasks,vector<vector<int>>& taskdis,vector<vector<Node*>>& connection_node,vector<vector<int>>& connection_task,vector<vector<long long>> dist,int& allcost,vector<int>& taskcost){
    int n=connection_node.size();//有n个连通分量
    for(int cur_connection=0;cur_connection<n;cur_connection++){
        //对每个连通分量进行任务分配————先对该连通分量的任务按照demand非递增排序
        sort(connection_task[cur_connection].begin(),connection_task[cur_connection].end(),[&](int id1,int id2){
        return tasks[id1].demand>tasks[id2].demand;}   
    );
        vector<Node*> nodeptr=connection_node[cur_connection];
        vector<int> taskid=connection_task[cur_connection];
        int tasksize=taskid.size();
        if(!dfs(tasks,nodes,nodeptr,taskid,0,tasksize,dist,allcost,taskcost)) return false;
    }
    return true;
}

int main(){
    int N,M,T;
   cin>>N>>M>>T;
    Graphmtx<Node,Edge> network(N);//构建图网络
    vector<Node> nodes(N);//存放节点。输入id为i+1的节点存储在nodes[i]中
    int real_id;//将要读入的(真实)id
    //读入顶点信息
    for(int i=0;i<N;i++){
        cin>>real_id>>nodes[real_id-1].availableGPU;
        nodes[real_id-1].ID=real_id-1;
        network.insertVertice(nodes[real_id-1]);
    }
    Edge Toinsert;//将要插入的边
    int a,b;
    //读入边信息
    for(int i=0;i<M;i++){
        cin>>a>>b>>Toinsert.path_cost>>Toinsert.bandwidth;
        Toinsert.v1id=a-1;
        Toinsert.v2id=b-1;
        network.insertEdgeByID(Toinsert.v1id, Toinsert.v2id, Toinsert);
    }
    vector<Task> tasks(T);//存放任务。输入id为i+1的任务存放在tasks[i]中
    vector<vector<int>> taskdistr(N);//taskdistr[i]存放输入ID为i+1的节点当前面对的任务的task_id

    network.computeConnect();
    vector<vector<Node*>> connection_node=network.getConnection();//得到网络的连通信息,connetion_node[i]是一个节点指针向量，存放编号为i的连通分量中包含的节点

    vector<vector<int>> connection_task(connection_node.size()); //connection_task[i]存放编号为i的连通分量中包含的任务的id
    int real_taskid,real_startid;
    //读入任务信息
    for(int i=0;i<T;i++){
        cin>>real_taskid>>real_startid>>tasks[i].demand;
        tasks[real_taskid-1].ID=real_taskid-1;
        tasks[real_taskid-1].startNodeid=real_startid-1;
        tasks[real_taskid-1].endNodeid=real_startid-1;
        //给对应id为real_startid节点分配任务
        taskdistr[tasks[real_taskid-1].startNodeid].push_back(tasks[real_taskid-1].ID); 
    }

    vector<int> taskcost(T,0);
    auto[dist,next] = network.floydDistNext();
    //收集每个连通分量中需要面对的的所有任务的id
    for(int i=0;i<connection_node.size();i++){
        for(auto x:connection_node[i]){
            for(auto taskid:taskdistr[(*x).ID]){
                connection_task[i].push_back(taskid);
            }
        }
    }

    int allcost=0;

    if(simple_optimization(network, nodes, tasks,taskdistr,connection_node,connection_task,dist,allcost,taskcost)){
        for(int i=0;i<T;i++){
            cout<<tasks[i].ID+1<<" "<<tasks[i].startNodeid+1<<" "<<tasks[i].endNodeid+1<<" "<<taskcost[i]<<endl;
        }
        for(int i=0;i<N;i++){
            cout<<nodes[i].ID+1<<" "<<nodes[i].occupiedGPU<<endl;
        }
        cout<<allcost<<endl;
    }
    else cout<<"该任务不可优化"<<endl;
}

