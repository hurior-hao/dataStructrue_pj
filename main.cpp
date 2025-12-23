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
//将指定的过载节点中的一个任务迁移到其他连通的可容纳该任务的节点
bool transfor_simple(Graph<Node,Edge>& network,vector<Node>& nodes,vector<Task>& tasks,vector<vector<int>>& taskdis,int curfullid,int curtaskid){
    int N=nodes.size();
    vector<int> hasexamin(N,0);
    deque<int> a;
    a.push_back(curfullid);
    hasexamin[curfullid]=1;
    while(!a.empty()){
        int curExaminID=a.front();
        if(curExaminID!=curfullid&&nodes[curExaminID].availableGPU-nodes[curExaminID].occupiedGPU>=tasks[curtaskid].demand){
            taskdis[curExaminID].push_back(curtaskid);
            taskdis[curfullid].pop_back();
            tasks[curtaskid].endNodeid=curExaminID;
            nodes[curfullid].occupiedGPU-=tasks[curtaskid].demand;
            nodes[curExaminID].occupiedGPU+=tasks[curtaskid].demand;
            return true;
            break;
        }
        //当前队首节点不能承载待转移的任务，就将其弹出队列，同时将其未入队过的邻居入队
        a.pop_front();
        vector<Node*> neibors=network.getAllNeighbor(nodes[curExaminID]);
        for(auto x : neibors){
            int id=(*x).ID;
            if(!hasexamin[id]){a.push_back(id);hasexamin[id]=1;}
        }
    }
    return false;
}

bool simple_optimization(Graph<Node,Edge>& network,vector<Node>& nodes,vector<Task>& tasks,vector<int>& isfull,vector<int>& fullver,vector<int>& nofullver,vector<vector<int>>& taskdis){
    while(!fullver.empty()){
        int curfullid=fullver.back();//将要进行处理的过载节点id
        int curfullid_task_size=taskdis[curfullid].size();
        int curtaskid_index=curfullid_task_size-1;
        int curtaskid=taskdis[curfullid][curtaskid_index];//默认首先转移任务向量末尾的那个任务
        while(nodes[curfullid].occupiedGPU>nodes[curfullid].availableGPU){
            assert(!taskdis[curfullid].empty());
            transfor_simple(network,nodes,tasks,taskdis,curfullid,curtaskid);
            //如果转移成功，那么考虑前面一位的任务是否需要转移;如果转移失败，那么考虑前面一位任务能否转移，所以无所如何要curtaskid--;
            curtaskid_index--;
            if(curtaskid_index==-1) break;//如果已经把所有任务都考虑完了，那么直接break，然后下面的if语句考虑当前过载的节点是否已经不过载
            else{curtaskid=taskdis[curfullid][curtaskid_index];continue;}    
        }

        if(curtaskid_index==-1&&nodes[curfullid].occupiedGPU>nodes[curfullid].availableGPU) return false;//如果仍然过载，说明该任务不可优化
        fullver.pop_back();
    }
    return true;
}

bool improved_optimization(Graph<Node,Edge>& network,vector<Node>& nodes,vector<Task>& tasks,vector<int>& isfull,vector<int>& fullver,vector<int>& nofullver,vector<vector<int>>& taskdis){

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
    int c;
    for(int i=0;i<T;i++){
        cin>>tasks[i].ID>>c>>tasks[i].demand;
        tasks[i].startNodeid=c-1;
        tasks[i].ID--;
        tasks[i].endNodeid=c-1;
        nodes[tasks[i].startNodeid].occupiedGPU+=tasks[i].demand;
        taskdistr[tasks[i].startNodeid].push_back(tasks[i].ID);
        if(nodes[tasks[i].startNodeid].occupiedGPU>nodes[tasks[i].startNodeid].availableGPU){
            isfull[tasks[i].startNodeid]=1;
        }
    }
    for(int i=0;i<N;i++){
        if(isfull[i]) fullver.push_back(i);
        else nofullver.push_back(i);
    }


    if(simple_optimization(network, nodes, tasks,isfull,fullver,nofullver,taskdistr)){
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

