#define maxVertices 50
#define maxEdges 3000
#define maxWeight 1000
#include <bits/stdc++.h>
using namespace std;

template <class T,class E>
class Graph{
protected:
    int numedges;
    int numvertices;
public:
    bool empty(){return numedges==0;}
    bool full(){return numvertices==maxVertices||numedges==numvertices*(numvertices-1)/2;}
    int vertices_num(){return numvertices;}
    int edges_num(){return numedges;}
    virtual T* get_vertice(int i)=0;
    virtual E get_edge(int i,int j)=0;//返回v[i]和v[j]之间的边
    virtual int get_vertice_pos(T v)=0;
    virtual int getFirstNeighborPos(T v)=0;
    virtual int getNextNeighborPos(T v,T w)=0;
    virtual vector<T*> getAllNeighbor(T v)=0;
    virtual bool insertVertice(T& v)=0;
    virtual bool insertEdge(T v1,T v2,E e)=0;
    virtual bool removeVertice(T v)=0;
    virtual bool removeEdge(T v1,T v2)=0;
};