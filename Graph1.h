#include "Graph.h"
#include <bits/stdc++.h>
#include <utility>
using namespace std;

int INFLL=1e9;

template<class T,class E>
class Graphmtx : public Graph<T,E>{
private:
    vector<T*> verticeslist;
    E** edge;
    vector<vector<bool>> hasedge;
    int numedges;
    int numvertices;
    int cap;
    vector<int> connect;
    vector<vector<T*>> connection;
public:
    Graphmtx(int cur_maxVertices){
        cap=cur_maxVertices;
        numedges=0;
        numvertices=0;
        verticeslist.resize(cap);
        edge=new E*[cur_maxVertices];
        connect=vector<int>(cap,-1);
        for(int i=0;i<cur_maxVertices;i++){
            edge[i]=new E[cur_maxVertices];
        }
        hasedge=vector<vector<bool>>(cur_maxVertices,vector<bool>(cur_maxVertices,false));
    }
    Graphmtx(){
        cap=maxVertices;
        numedges=0;
        numvertices=0;
        verticeslist.resize(cap);
        edge=new E*[maxVertices];
        connect=vector<int>(cap,-1);
        for(int i=0;i<maxVertices;i++){
            edge[i]=new E[maxVertices];
        }
        hasedge=vector<vector<bool>>(cap,vector<bool>(cap,false));
    }
    ~Graphmtx(){
        for(int i=0;i<cap;i++)delete[] edge[i];
        delete[] edge;
    }

    T* get_vertice(int id){return verticeslist[id];}

    E get_edge(int i,int j){return edge[i][j];}
    
    int get_vertice_id(T v){
        for(int i=0;i<numvertices;i++){
            if(*verticeslist[i]==v)
                return i;
        }
        return -1;
    }

    int getFirstNeighborid(T v){
        int pos=get_vertice_id(v);
        for(int i=0;i<numvertices;i++){
            if(hasedge[pos][i])
                return i;
        }
        return -1;
    }

    int getNextNeighborid(T v,T w){
        int poscur=get_vertice_id(v);
        int posFirstNeighbor=get_vertice_id(w);
        for(int j=posFirstNeighbor+1;j<numvertices;j++){
            if(hasedge[poscur][j])
                return j;
        }
        return -1;
    }

    vector<T*> getAllNeighid(T v){
        vector<T*> result;
        int pos=get_vertice_id(v);
        for(int i=0;i<numvertices;i++){
            if(hasedge[pos][i]){
                result.push_back(verticeslist[i]);
            }
        }
        return result;
    }

    bool insertVertice(T& v){
        if(numvertices==cap) return false;
        int id=v.ID;
        verticeslist[id]=&v;
        numvertices++;
        return true;
    }

    bool insertEdge(T v1,T v2,E e){
         int pos1=get_vertice_id(v1),pos2=get_vertice_id(v2);
        if(numedges==numvertices*(numvertices-1)/2){
            if(!hasedge[pos1][pos2]) return false;
            edge[pos1][pos2]=e;
            edge[pos2][pos1]=e;
            return true;
        }
        edge[pos1][pos2]=e;
        edge[pos2][pos1]=e;
        hasedge[pos1][pos2]=true;
        hasedge[pos2][pos1]=true;
        Union(*verticeslist[pos1],*verticeslist[pos2]);
        numedges++;
        return true;
    }

    int** getCostMatrix(){
        int** cost;
        cost = new int*[cap];
        for(int i=0;i<cap;i++) cost[i]=new int[cap];
        for(int i=0;i<cap;i++){
            for(int j=0;j<cap;j++){
                if(hasedge[i][j])
                cost[i][j]=edge[i][j].path_cost;
                else
                cost[i][j]=INFLL;
            }
        }
        return cost;
    }

    /*edge=new E*[cur_maxVertices];
        connect=vector<int>(cap,-1);
        for(int i=0;i<cur_maxVertices;i++){
            edge[i]=new E[cur_maxVertices];
        }*/

    bool insertEdgeByID(int id1,int id2,E e){
        if(numedges==numvertices*(numvertices-1)/2){
            if(!hasedge[id1][id2]) return false;
            edge[id1][id2]=e;
            edge[id2][id1]=e;
            return true;
        }
        edge[id1][id2]=e;
        edge[id2][id1]=e;
        hasedge[id1][id2]=true;
        hasedge[id2][id1]=true;
        numedges++;
        Union(*verticeslist[id1],*verticeslist[id2]);
        return true;
    }

    bool removeVertice(T v){
        return false;
    }

    bool removeEdge(T v1,T v2){
        return false;
    }

    void computeConnect(){
        int kinds=0;
        vector<int> behalfid;
        for(int i=0;i<cap;i++){
            if(connect[i]<0){
                kinds++;
                behalfid.push_back(i);
            }
        }
        connection=vector<vector<T*>>(kinds);//connection的kinds个分量每个都代表一个连通分量，存放该分量中的节点的指针
        for(int i=0;i<cap;i++){
            int curbehalfid=find(*verticeslist[i]);//找到id为i的节点的所属分量代表元的id
            for(int j=0;j<kinds;j++){
                if(curbehalfid==behalfid[j]){
                    connection[j].push_back(verticeslist[i]);
                    break;
                }
            }
        }
    }
    vector<vector<T*>> getConnection(){return connection;}
    pair<vector<vector<int>>, vector<vector<int>>> floydDistNext() {
    vector<vector<int>> dist(cap, vector<int>(cap, INFLL));
    vector<vector<int>> nxt(cap, vector<int>(cap, -1));

    for(int i = 0; i < cap; i++){
        dist[i][i] = 0;
        nxt[i][i] = i;
    }

    // 初始化边
    for(int i = 0; i < cap; i++){
        for(int j = 0; j < cap; j++){
            if(hasedge[i][j]){
                int w = (int)edge[i][j].path_cost;
                if(w < dist[i][j]){
                    dist[i][j] = w;
                    nxt[i][j] = j;   // i->j 下一跳就是 j
                }
            }
        }
    }

    // Floyd + 更新 nxt
    for(int k = 0; k < cap; k++){
        for(int i = 0; i < cap; i++){
            if(dist[i][k] == INFLL) continue;
            for(int j = 0; j < cap; j++){
                if(dist[k][j] == INFLL) continue;
                long long nd = dist[i][k] + dist[k][j];
                if(nd < dist[i][j]){
                    dist[i][j] = nd;
                    nxt[i][j] = nxt[i][k]; // i->j 的下一跳继承 i->k 的下一跳
                }
            }
        }
    }

    return {dist, nxt};

}

    int size() const { return cap; }
    bool hasEdgeByID(int u,int v) const { return hasedge[u][v]; }
    int getBandwidthByID(int u,int v) const { return edge[u][v].bandwidth; }


    
protected:
    //返回类代表元的id
    int find(T v){
        int id=v.ID;
        while(connect[id]>=0){
            id=connect[id];
        }
        return id;
    }

    void Union(T v1,T v2){
        int par_id_1=find(v1),par_id_2=find(v2);
        if(par_id_1==par_id_2) return;
        if(connect[par_id_1]>connect[par_id_2]){connect[par_id_2]+=connect[par_id_1];connect[par_id_1]=par_id_2;return;}
        connect[par_id_1]+=connect[par_id_2];
        connect[par_id_2]=par_id_1;
        return;
    }

    /*bool empty(){return numedges==0;}
    bool full(){return numvertices==maxVertices||numedges==numvertices*(numvertices-1)/2;}
    int vertices_num(){return numvertices;}
    int edges_num(){return numedges;}
    virtual T get_vertice(int i)=0;
    virtual E get_edge(int i,int j)=0;//返回v[i]和v[j]之间的边
    virtual int get_vertice_pos(T v)=0;
    virtual int getFirstNeighborPos(T v)=0;
    virtual int getNextNeighborPos(T v,T w)=0;
    virtual bool insertVertice(T v)=0;
    virtual bool insertEdge(T v1,T v2,E e)=0;
    virtual bool removeVertice(T v)=0;
    virtual bool removeEdge(T v1,T v2);*/
};
