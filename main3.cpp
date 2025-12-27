#include <bits/stdc++.h>
#include "Graph1.h"
using namespace std;

static const int INF = 1e9;

struct Node{
    int ID;
    int availableGPU;
    int occupiedGPU;
    bool operator==(const Node& other) const { return ID==other.ID; }
    Node(){ occupiedGPU=0; ID=-1; availableGPU=0; }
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

static vector<int> restorePath(int u, int v, const vector<vector<int>>& nxt){
    // 返回节点序列 u -> ... -> v；若不可达返回空
    if(u<0 || v<0) return {};
    if(nxt[u][v] == -1) return {};
    vector<int> path;
    path.push_back(u);
    while(u != v){
        u = nxt[u][v];
        if(u == -1) return {};
        path.push_back(u);
        // 安全保险，防止死循环
        if((int)path.size() > 200) return {};
    }
    return path;
}

static vector<pair<int,int>> pathToEdges(const vector<int>& path){
    vector<pair<int,int>> edges;
    for(int i=0;i+1<(int)path.size();i++){
        int a=path[i], b=path[i+1];
        if(a>b) swap(a,b);
        edges.push_back({a,b});
    }
    return edges;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N,M,T;
    cin >> N >> M >> T;

    Graphmtx<Node,Edge> network(N);
    vector<Node> nodes(N);

    // 读节点
    for(int i=0;i<N;i++){
        int real_id, cap;
        cin >> real_id >> cap;
        int id = real_id-1;
        nodes[id].ID = id;
        nodes[id].availableGPU = cap;
        nodes[id].occupiedGPU = 0;
        network.insertVertice(nodes[id]);
    }

    // 读边
    for(int i=0;i<M;i++){
        int u,v,pc,bw;
        cin >> u >> v >> pc >> bw;
        Edge e;
        e.v1id = u-1;
        e.v2id = v-1;
        e.path_cost = pc;
        e.bandwidth = bw;
        network.insertEdgeByID(e.v1id, e.v2id, e);
    }

    vector<Task> tasks(T);
    vector<vector<int>> tasksOnNode(N);

    // 读任务
    for(int i=0;i<T;i++){
        int tid, s, d;
        cin >> tid >> s >> d;
        int id = tid-1;
        tasks[id].ID = id;
        tasks[id].startNodeid = s-1;
        tasks[id].endNodeid = s-1;
        tasks[id].demand = d;
        tasksOnNode[s-1].push_back(id);
        nodes[s-1].occupiedGPU += d; // 初始占用
    }

    // Floyd
    auto floydRes = network.floydDistNext();
    auto &dist = floydRes.first;
    auto &nxt  = floydRes.second;


    // ====== Step 1：找出必须迁移的任务（仅来自过载节点）======
    vector<int> mustMove; // task ids
    for(int u=0; u<N; u++){
        int overflow = nodes[u].occupiedGPU - nodes[u].availableGPU;
        if(overflow <= 0) continue;

        auto& vec = tasksOnNode[u];
        // 需求大优先迁走，减少迁移次数
        sort(vec.begin(), vec.end(), [&](int a, int b){
            return tasks[a].demand > tasks[b].demand;
        });

        int freed = 0;
        for(int tid : vec){
            if(freed >= overflow) break;
            mustMove.push_back(tid);
            freed += tasks[tid].demand;
        }

        if(freed < overflow){
            // 本节点任务全迁也不够释放？说明输入本身矛盾（任务需求统计不一致）
            cout << "该任务不可优化\n";
            return 0;
        }
    }

    // ====== Step 2：为 mustMove 任务选目标节点（按 dist 升序）======
    vector<long long> taskCost(T, 0);
    long long totalCost = 0;

    // 记录每个迁移任务的路径（节点序列）
    vector<vector<int>> movePath(T);

    // 为了稳定：先按 demand 大的任务分配目标（减少失败概率）
    sort(mustMove.begin(), mustMove.end(), [&](int a, int b){
        return tasks[a].demand > tasks[b].demand;
    });

    for(int tid : mustMove){
        int s = tasks[tid].startNodeid;
        int d = tasks[tid].demand;

        // 构造候选节点列表：按 dist[s][v] 升序
        vector<int> cand;
        cand.reserve(N);
        for(int v=0; v<N; v++){
            if(v==s) continue; // mustMove 任务必须离开过载源节点
            if(dist[s][v] >= INF) continue; // 不可达
            int freeGpu = nodes[v].availableGPU - nodes[v].occupiedGPU;
            if(freeGpu >= d) cand.push_back(v);
        }
        sort(cand.begin(), cand.end(), [&](int a, int b){
            return dist[s][a] < dist[s][b];
        });

        if(cand.empty()){
            cout << "该任务不可优化\n";
            return 0;
        }

        int best = cand[0];
        tasks[tid].endNodeid = best;

        // 更新负载
        nodes[s].occupiedGPU -= d;
        nodes[best].occupiedGPU += d;

        long long c = 1LL * d * dist[s][best];
        taskCost[tid] = c;
        totalCost += c;

        // 记录路径用于带宽调度
        auto path = restorePath(s, best, nxt);
        if(path.empty()){
            // 按理 dist 可达就不该空，这里防御一下
            cout << "该任务不可优化\n";
            return 0;
        }
        movePath[tid] = path;
    }

    // ====== 高级要求输出（任务 + 节点负载 + 总cost）======
    for(int i=0;i<T;i++){
        cout << tasks[i].ID+1 << " " << tasks[i].startNodeid+1 << " "
             << tasks[i].endNodeid+1 << " " << taskCost[i] << "\n";
    }
    for(int i=0;i<N;i++){
        cout << nodes[i].ID+1 << " " << nodes[i].occupiedGPU << "\n";
    }
    cout << totalCost << "\n";

    // ====== Step 3：带宽分轮调度（只对真正发生迁移的任务）======
    vector<int> pending;
    pending.reserve(mustMove.size());
    for(int tid : mustMove){
        if(tasks[tid].endNodeid != tasks[tid].startNodeid) pending.push_back(tid);
    }

    // 按路径长度（边数）升序，短路径优先更容易塞进同一轮
    sort(pending.begin(), pending.end(), [&](int a, int b){
        return (int)movePath[a].size() < (int)movePath[b].size();
    });

    // 预先把每条边的带宽存起来（无向边，key=(min,max)）
    map<pair<int,int>, int> baseBw;
    for(int u=0; u<N; u++){
        for(int v=u+1; v<N; v++){
            if(network.hasEdgeByID(u,v)){
                baseBw[{u,v}] = network.getBandwidthByID(u,v);
            }
        }
    }

    vector<vector<pair<int, vector<int>>>> schedule; 
    // schedule[timestep] : list of (taskid, pathNodes)

    while(!pending.empty()){
        // 本轮剩余带宽
        map<pair<int,int>, int> rem = baseBw;

        vector<int> nextPending;
        vector<pair<int, vector<int>>> thisRound;

        for(int tid : pending){
            auto edges = pathToEdges(movePath[tid]);
            bool ok = true;
            for(auto &e : edges){
                if(rem[e] <= 0){ ok=false; break; }
            }
            if(ok){
                for(auto &e : edges) rem[e]--;
                thisRound.push_back({tid, movePath[tid]});
            }else{
                nextPending.push_back(tid);
            }
        }

        // 如果这一轮一个都放不进去，说明带宽为0或路径边缺失等异常 -> 无解
        if(thisRound.empty()){
            // 仍然输出已完成部分（可选），但这里按“不可行”处理
            cout << 0 << "\n";
            cout << "该任务不可优化\n";
            return 0;
        }

        schedule.push_back(thisRound);
        pending.swap(nextPending);
    }

    // ====== 附加输出：总轮次 + 每轮迁移信息（taskid + 路径）======
    cout << (int)schedule.size() << "\n";
    for(int t=0; t<(int)schedule.size(); t++){
        cout << "time_step " << (t+1) << "\n";
        for(auto &it : schedule[t]){
            int tid = it.first;
            auto &path = it.second;
            cout << (tid+1) << " ";
            for(int i=0;i<(int)path.size();i++){
                if(i) cout << "->";
                cout << (path[i]+1);
            }
            cout << "\n";
        }
    }

    return 0;
}
