#include <iostream>
#include <cstring>
//6 6#include <algorithm>
#include <vector>
using namespace std;
#define N 101
#define INF 0x3f3f3f3f#include <iostream>
#include <cstring>
#include <fstream>
#include <vector>
using namespace std;
#define N 101
#define INF 0x3f3f3f3f

int n;
bool str[N];//已到顶点集
int dis[N];//到此顶点的最短路径
vector<vector<int>> g(N, vector<int>(N, INF));//g[1][2]表示从顶点1到顶点2路径的长度

void dijkstra(){
    memset(dis,INF,sizeof(dis));
    memset(str, 0, sizeof(str));
    dis[0]=0;
    for(int i=0;i<n;i++){
        int temp=-1;
        for(int j=0;j<n;j++){
            if(!str[j]&&(temp==-1||dis[j]<dis[temp])){
                temp=j;
            }
        }
        if(temp==-1)break;
        for(int j=0;j<n;j++){
            if(g[temp][j]!=INF){
                dis[j]=min(dis[j],dis[temp]+g[temp][j]);
            }
        }
        str[temp]=true;
    }
    for(int i=0;i<n;i++){
        if(dis[i]==INF){
            cout << -1 << " ";
        }
        else{
            cout << dis[i] << " ";
        }
    }


}

void Read_file(vector<vector<int>>& graph){
    fstream fin(R"(D:\Rail desinner\test.txt)");//路径可改
    if(!fin){
        cout << "Failed to open file" << endl;
        return;
    }
    int temp;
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


int main(){
    n=10;
    Read_file(g);
    dijkstra();
    return 0;
}

int n,m;
bool str[N];//已到顶点集
int dis[N];//到此顶点的最短路径
int g[N][N];//g[1][2]表示从顶点1到顶点2路径的长度

void dijkstra(){
    memset(dis,INF,sizeof(dis));
    memset(str, 0, sizeof(str));
    dis[1]=0;
    for(int i=1;i<=n;i++){
        int temp=-1;
        for(int j=1;i<=n;j++){
            if(!str[j]&&(temp==-1||dis[j]<dis[temp])){
                temp=j;
            }
        }
        for(int j=1;j<=n;j++){
            dis[j]=min(dis[j],dis[temp]+g[temp][j]);
        }
        str[temp]=true;
    }
    for(int i=1;i<=n;i++){
        if(dis[i]==INF){
            cout << -1 << " ";
        }
        else{
            cout << dis[i] << " ";
        }
    }


}


int main(){
    memset(g,INF,sizeof(g));
    cin >> n >>m;
    while(m--){
        int x,y,z;
        cin >>x >>y >>z;
        g[x][y]=min(g[x][y],z);
    }
    dijkstra();


    return 0;
}
