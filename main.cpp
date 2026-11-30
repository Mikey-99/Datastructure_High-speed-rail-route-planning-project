#include <iostream>
#include <cstring>
#include <fstream>
#include <vector>
#include <cmath>
using namespace std;
#define N 101
#define INF 0x3f3f3f3f

int n;
vector<vector<int>> g(N, vector<int>(N, INF));//g[1][2]表示从顶点1到顶点2路径的长度

int dijkstra(int start,int end){
    vector<bool> vis(N,false);
    vector<int> dis(N,INF);
    dis[start]=0;
    for(int i=0;i<n;i++){
        int temp=-1;
        for(int j=0;j<n;j++){
            if(!vis[j]&&(temp==-1||dis[j]<dis[temp])){
                temp=j;
            }
        }
        for(int j=0;j<n;j++){
            if(g[temp][j]!=INF){
                dis[j]=min(dis[j],dis[temp]+g[temp][j]);
            }
        }
        vis[temp]=true;
    }
    /*for(int i=0;i<n;i++){
        if(dis[i]==INF){
            cout << -1 << " ";
        }
        else{
            cout << dis[i] << " ";
        }
    }*/
   return dis[end];


}

void Read_file(vector<vector<int>>& graph){
    fstream fin(R"(D:\Rail desinner\test.txt)");
    if(!fin){
        cout << "Failed to open file" << endl;
        return;
    }
    int temp,p;
    int sum=0;
    while(fin>> p){
        sum++;
    }
    n=sqrt(sum);
    fin.clear();
    fin.seekg(0);
    for(int i=0;i<n;i++){
        for(int j=0;j<n;j++){
            fin >> temp;
            if(i==j){
                graph[i][j]=0;
            }
            else if(temp!=0){
                graph[i][j]=temp;
            }
            
        }
    }
    fin.close();
}

void Planning(vector<vector<int>>& graph){
    int start,end1,end2;
    cout << "Please enter the starting vertex :";
    cin >> start;
    cout << "Please enter the destination1 vertex :";
    cin >> end1;
    cout << "Please enter the destination2 vertex :";
    cin >> end2;
    int dis1=dijkstra(start,end1);
    int dis2=dijkstra(start,end2);
    int min_dis=dis1<dis2?dis1:dis2;
    int tag1,tag2;
    if(min_dis==dis1){
        tag1=end1;
        tag2=end2;
    }
    else{
        tag1=end2;
        tag2=end1;
    }
    int distance=min_dis+dijkstra(tag1,tag2);
    cout<<"The shortest distance from vertex " << start <<" to vertex " <<tag1
    << " and then from " << tag1 << " to " << tag2 << " total distance is: " << distance << endl;
}

int main(){
    Read_file(g);
    Planning(g);
    return 0;
}