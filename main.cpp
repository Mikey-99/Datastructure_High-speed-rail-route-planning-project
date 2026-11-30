#include <iostream>
#include <cstring>
#include <fstream>
#include <vector>
#include <cmath>
using namespace std;
#define N 101
#define INF 0x3f3f3f3f

int n;
vector<bool> vis(N,false);
vector<int> dis(N,INF);
vector<vector<int>> g(N, vector<int>(N, INF));//g[1][2]表示从顶点1到顶点2路径的长度

int dijkstra(int start,int end){
    vis.assign(N,false);
    dis.assign(N,INF);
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

vector<bool> tag1(N,false);
void Planning(vector<vector<int>>& graph,int start,int num,vector<int> &end){
    vector<vector<int>> temp;
    int sum=num;
    if(sum==0)return;
    
    for(int i=1;i<=num;i++){
        if(!tag1[i]){
            temp.push_back({dijkstra(start,end[i]),end[i],i});
        }
        
    }
    int min_dis=INF;
    int tag;
    int tag_index;
    for(vector<vector<int>>::iterator it=temp.begin(); it!=temp.end();++it){
        if((*it)[0]<min_dis){
            min_dis=(*it)[0];
            tag=(*it)[1];
            tag_index=(*it)[2];
        }
    }
    tag1[tag_index]=true;

    if(min_dis == INF)
    {
        cout << "No reachable destination left!\n";
        return;
    }

    cout << "The shortest path is from vertex " << start << " to vertex " << tag << " with distance " << min_dis << endl;
    sum=sum-1;
    Planning(graph,tag,num,end);
}

int main(){
    Read_file(g);
    int start;
    cout << "Please enter the starting vertex: ";
    cin >> start;
    fill(tag1.begin(), tag1.end(), false);
    /*int num=3;
    vector<int> end(num+1); // Index 0 will not be used
    for(int i=1;i<=num;i++){
        cout << "Please enter the destination" << i << " vertex :";
        cin >> end[i];
    }*/
   int x;
   int num=0;
   vector<int> end;
   end.push_back(-1);
   while(cin>>x){
    if(x==-1)break;
    num++;
    end.push_back(x);
   }
    tag1[start]=true;
    Planning(g, start,num,end);
    return 0;
}