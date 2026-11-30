#include <iostream>
#include <cstring>
#include <stack>
#include <queue>
using namespace std;
#define N 101
#define INF 0x3f3f3f3f



void visit(int v){
    cout << v << " ";
}

vector<bool>visited1(N,false);
void DFS(vector<vector<int>>& graph,int v){
    visit(v);
    visited1[v]=true;
    for(int i=0;i<graph[v].size();++i){
        if(!visited1[i]&&graph[v][i]==1){
            DFS(graph,i);
        }
    }
}

void BFS(vector<vector<int>>& graph,int v){
    vector<bool>visited2(N,false);
    queue<int> q;
    q.push(v);
    visited2[v]=true;
    while(!q.empty()){
        int temp=q.front();
        q.pop();
        visit(temp);
        for(int i=0;i<graph[temp].size();++i){
            if(!visited2[i]&&graph[temp][i]==1){
                q.push(i);
                visited2[i]=true;
            }
        }
    }
}

void dijkstra(vector<vector<int>>& graph,int start){
    vector<int> dis(graph.size(),INF);
    vector<bool> visited3(graph.size(),false);
    dis[start]=0;
    for(int i=0;i<graph.size();++i){
        int temp=-1;
        for(int j=0;j<graph.size();++j){
            if(!visited3[j]&&(temp==-1 || dis[j]<dis[temp])){
                temp=j;
            }
        }
        for(int j=0;j<graph.size();++j){
            dis[j]=min(dis[j],dis[temp]+graph[temp][j]);
        }
        visited3[temp]=true;
    }
    for(int i=0;i<graph.size();++i){
        if(dis[i]==INT_MAX){
            cout << -1 << " ";
        }
        else{
            cout << dis[i] << " ";
        }
    }

}



int main(){
    vector<vector<int>> graph(6,vector<int>(6,INF));
    graph[0][1]=3;
    graph[0][2]=2;
    graph[1][0]=3;
    graph[1][3]=5;
    graph[2][0]=2;
    graph[2][4]=7;
    graph[3][1]=5;
    graph[3][5]=1;
    graph[4][2]=7;
    graph[4][5]=4;
    graph[5][4]=4;
    graph[5][3]=1;

    /*DFS(graph, 0);
    cout << endl;
    BFS(graph,0);
    cout << endl;*/
    dijkstra(graph,0);
    return 0;
}
