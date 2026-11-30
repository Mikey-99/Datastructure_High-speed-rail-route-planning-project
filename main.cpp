#include <iostream>
#include <cstring>
//6 6#include <algorithm>
#include <vector>
using namespace std;
#define N 101
#define INF 0x3f3f3f3f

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
