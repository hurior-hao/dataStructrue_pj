#include <bits/stdc++.h>
#include "Graphmtx.h"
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
    int v1id;//所连接的节点1的ID
    int v2id;//所连接的节点2的ID
    int path_cost;
    int bandwidth;
};

struct Task{
    int ID;
    int startNodeid;
    int endNodeid;
    int demand;
};

/*以下各个参数含义：
tasks为输入的任务列表，tasks[i]是ID为i的任务
nodes为输入的节点列表，nodes[i]是ID为i的节点
nodeptr为当前连通分量中所含节点的节点指针
taskid为当前连通分量中所含任务的任务ID
k表示当前正在迁移第k个（从0开始）任务
tasksize为taskid.size（），即当前连通分量中的任务数量
dist为使用Floyd算法求得的最短路径（二维向量）
allcost维护整个问题中的总消耗
taskcost[i]维护ID为i的任务在整个迁移过程中的消耗

order是预处理好的节点访问顺序：
order[conn_idx][s] 是“连通分量 conn_idx 内节点指针列表”，按 dist[s][node] 升序排列
conn_idx 表示当前正在处理的连通分量编号
*/
bool dfs(vector<Task>& tasks,vector<Node>& nodes,vector<Node*>& nodeptr,vector<int>& taskid,int k,int tasksize,
         vector<vector<int>>& dist,int& allcost,vector<int>& taskcost,
         const vector<vector<vector<Node*>>>& order,int conn_idx){//k表示当前处理到该连通分量中的第几个任务(0-based)
    if(k==tasksize) return true;
    int curtaskid=taskid[k];
    int need=tasks[curtaskid].demand;

    // 直接使用预排序好的顺序：order[conn_idx][startNode]
    int s = tasks[curtaskid].startNodeid;
    const auto& nodeptr_ordered = order[conn_idx][s];

    for(auto x: nodeptr_ordered){
        if((*x).availableGPU-(*x).occupiedGPU>=need){
            allcost+=tasks[curtaskid].demand*dist[tasks[curtaskid].startNodeid][(*x).ID];
            (*x).occupiedGPU+=need;
            tasks[curtaskid].endNodeid=(*x).ID;
            taskcost[curtaskid]+=tasks[curtaskid].demand*dist[tasks[curtaskid].startNodeid][(*x).ID];

            if(dfs(tasks,nodes,nodeptr,taskid,k+1,tasksize,dist,allcost,taskcost,order,conn_idx)) return true;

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

/*以下为各个参数的含义：
network表示根据输入所建立的图网络
nodes为输入的节点列表
tasks为输入的任务列表
taskdis是一个二维向量，taskdis[i]中存放着ID为i的任务起始时要面对的任务的id
connection_node[i]表示图网络中第i个连通分量中所含的节点的指针
connection_task[i]表示图网络第i个连通分量中所含的任务的id
dist存放着Floyd算法求出的最短路径
allcost维护整个问题的消耗
taskcost[i]维护id为i的任务的迁移消耗


*/
bool advanced_optimization(Graph<Node,Edge>& network,vector<Node>& nodes,vector<Task>& tasks,vector<vector<int>>& taskdis,
                           vector<vector<Node*>>& connection_node,vector<vector<int>>& connection_task,
                           vector<vector<int>>& dist,int& allcost,vector<int>& taskcost){
    int n=connection_node.size();//有n个连通分量

    // 预处理：order[conn][s] = 该连通分量内节点指针，按 dist[s][node] 升序
    vector<vector<vector<Node*>>> order(n, vector<vector<Node*>>(nodes.size()));
    for(int conn=0; conn<n; conn++){
        for(int s=0; s<(int)nodes.size(); s++){
            order[conn][s] = connection_node[conn];
            sort(order[conn][s].begin(), order[conn][s].end(), [&](Node* n1, Node* n2){
                return dist[s][n1->ID] < dist[s][n2->ID];
            });
        }
    }

    for(int cnn=0;cnn<n;cnn++){
        //对每个连通分量进行任务分配————先对该连通分量的任务按照demand非递增排序
        sort(connection_task[cnn].begin(),connection_task[cnn].end(),[&](int id1,int id2){
            return tasks[id1].demand>tasks[id2].demand;}
        );

        vector<Node*> nodeptr=connection_node[cnn];
        vector<int> taskid=connection_task[cnn];
        int tasksize=taskid.size();

        if(!dfs(tasks,nodes,nodeptr,taskid,0,tasksize,dist,allcost,taskcost,order,cnn)) return false;
    }
    return true;
}

//获得从节点s到节点t的路径
vector<int> getPath(int s,int t,const vector<vector<int>>& nxt){
    if(nxt[s][t]==-1) return {};
    vector<int> path;
    int cur=s;
    path.push_back(cur);
    while(cur!=t){
        cur=nxt[cur][t];
        if(cur==-1) return {};
        path.push_back(cur);
    }
    return path;
}

//main函数中的输入部分
void readInputPart(int N,int M,int T,
                   Graphmtx<Node,Edge>& network,
                   vector<Node>& nodes,
                   vector<Task>& tasks,
                   vector<vector<int>>& taskdistr,
                   vector<vector<Node*>>& connection_node,
                   vector<vector<int>>& connection_task){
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
    network.computeConnect();
    connection_node=network.getConnection();//得到网络的连通信息,connetion_node[i]是一个节点指针向量，存放编号为i的连通分量中包含的节点
    connection_task=vector<vector<int>>(connection_node.size()); //connection_task[i]存放编号为i的连通分量中包含的任务的id
    int real_taskid,real_startid;
    //读入任务信息
    for(int i=0;i<T;i++){
        cin>>real_taskid>>real_startid>>tasks[real_taskid-1].demand;
        tasks[real_taskid-1].ID=real_taskid-1;
        tasks[real_taskid-1].startNodeid=real_startid-1;
        tasks[real_taskid-1].endNodeid=real_startid-1;
        //给对应id为real_startid节点分配任务
        taskdistr[tasks[real_taskid-1].startNodeid].push_back(tasks[real_taskid-1].ID);
    }

    //收集每个连通分量中需要面对的的所有任务的id
    for(size_t i=0;i<connection_node.size();i++){
        for(auto x:connection_node[i]){
            for(auto taskid:taskdistr[(*x).ID]){
                connection_task[i].push_back(taskid);
            }
        }
    }
}

//分轮调度部分
void bandwidthSchedulingPart(int N,int T,
                            Graphmtx<Node,Edge>& network,
                            vector<Task>& tasks,
                            const vector<vector<int>>& next){
    //move收集需要迁移的任务
    vector<int> move; // 存 task id (0-based)
    for(int i=0;i<T;i++){
        if(tasks[i].startNodeid != tasks[i].endNodeid) move.push_back(i);
    }

    //对这些任务求迁移路径（节点序列）
    vector<vector<int>> pathNodes(T);
    for(int tid: move){
        pathNodes[tid] = getPath(tasks[tid].startNodeid, tasks[tid].endNodeid, next);
    }

    //这里采用“先对转移路径短（即总带宽占用小）的任务进行迁移”的贪心策略，也就是按路径长度对待迁移任务进行升序排序
    auto pathLen = [&](int tid){ return (int)pathNodes[tid].size()-1; };
    sort(move.begin(), move.end(), [&](int a,int b){
        return pathLen(a) < pathLen(b);
    });

    // 把每条边带宽读出来
    vector<vector<int>> bw(N, vector<int>(N, 0));
    for(int u=0;u<N;u++){
        for(int v=u+1;v<N;v++){
            if(network.hasEdgeByID(u,v)) bw[u][v] = network.getBandwidthByID(u,v);
        }
    }

    //分轮：不断从头开始遍历 move，能迁移就迁移并消耗带宽
    vector<vector<int>> rounds; // rounds[k] 存本轮迁移的 task id
    auto norm = [&](int a,int b){ if(a>b) swap(a,b); return make_pair(a,b); };

    while(!move.empty()){
        vector<vector<int>> remain = bw;   // 本轮剩余带宽
        vector<int> thisRound;
        vector<int> nextMove;

        for(int tid: move){
            // 判断当前带宽是否允许该任务迁移
            bool ok = true;
            auto &p = pathNodes[tid];
            for(int i=0;i+1<(int)p.size();i++){
                auto [u,v] = norm(p[i], p[i+1]); // u<v
                if(remain[u][v] <= 0){ ok=false; break; }
            }
            if(!ok){
                nextMove.push_back(tid);
                continue;
            }

            // 可以迁移的情况下：消耗路径上每条边 1 带宽
            for(int i=0;i+1<(int)p.size();i++){
                auto [u,v] = norm(p[i], p[i+1]);
                remain[u][v]--;
            }
            thisRound.push_back(tid);
        }

        rounds.push_back(thisRound);
        move.swap(nextMove);
    }

    //输出：总轮次 + 每轮 taskid 迁移路径
    cout << "total_step_number:" <<rounds.size() << "\n";
    for(int r=0;r<(int)rounds.size();r++){
        cout << "time_step " << (r+1) << "\n";
        for(int tid: rounds[r]){
            // 输出：taskid 路径（1-based）
            cout << (tid+1) << " ";
            auto &p = pathNodes[tid];
            for(int i=0;i<(int)p.size();i++){
                if(i) cout << "->";
                cout << (p[i]+1);
            }
            cout << "\n";
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N,M,T;
    if(!(cin>>N>>M>>T)) return 0;
    Graphmtx<Node,Edge> network(N);//构建图网络
    vector<Node> nodes(N);//存放节点。输入id为i+1的节点存储在nodes[i]中
    vector<Task> tasks(T);//存放任务。输入id为i+1的任务存放在tasks[i]中
    vector<vector<int>> taskdistr(N);//taskdistr[i]存放输入ID为i+1的节点当前面对的任务的task_id
    int allcost=0;//总迁移成本
    vector<int> taskcost(T,0);//维护每个任务的迁移成本
    vector<vector<Node*>> connection_node;//存储每个连通分量中包含的节点的指针
    vector<vector<int>> connection_task;//存储每个连通分量中包含的任务的id

    //读入信息
    readInputPart(N,M,T,network,nodes,tasks,taskdistr,connection_node,connection_task);
    //计算最短路径和next，next用于求解迁移路径
    auto[dist,next] = network.floydDistNext();

    //进行求解
    if(advanced_optimization(network, nodes, tasks,taskdistr,connection_node,connection_task,dist,allcost,taskcost)){
        for(int i=0;i<T;i++){
            cout<<tasks[i].ID+1<<" "<<tasks[i].startNodeid+1<<" "<<tasks[i].endNodeid+1<<" "<<taskcost[i]<<endl;
        }
        vector<int> finalGPU(N,0);
        for(int i=0;i<T;i++)
            finalGPU[tasks[i].endNodeid]+=tasks[i].demand;
        for(int i=0;i<N;i++){
            cout<<nodes[i].ID+1<<" "<<finalGPU[i]<<endl;
        }
        cout<<allcost<<endl;

        //分轮调度
        bandwidthSchedulingPart(N,T,network,tasks,next);

    }
    else cout<<"该任务不可优化"<<endl;
}
