#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <unordered_map>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif
using namespace std;

#define N 101
#define INF 0x3f3f3f3f

int n = 0;
vector<bool> vis(N, false);
vector<int> dis(N, INF);
vector<vector<int>> g(N, vector<int>(N, INF));//定义边的邻接矩阵
vector<vector<int>> Line;//定义线路的邻接矩阵
vector<bool> tag1(N, false);
unordered_map<string,int> mp;

struct Station
{
    int id;//站点编号
    vector<int> line;//站点属于哪几个线路
};

struct Edge
{
    int from;       // 起始站点
    int to;         // 终止站点
    int distance;   // 两站距离
    int line;       // 该区间所属线路
};
vector<Station>stations;//站的编号与线路
vector<Edge> edges; //站点之间的距离

//将Edges边表转化为邻接矩阵（边和线路两个矩阵）
void Init_graph()
{
    n=stations.size();
    g.assign(n,vector<int>(n,INF));
    Line.assign(n,vector<int>(n,0));
    //邻接矩阵对角线全为0
    for(int i=0;i<n;i++)
    {
        g[i][i]=0;


    }
    //给邻接矩阵赋值
    for(Edge e : edges)
    {    
        g[e.from][e.to] = e.distance;
        g[e.to][e.from] = e.distance;
        Line[e.from][e.to] = e.line;
        Line[e.to][e.from] = e.line;
    }

}


// 返回最短距离，pre 记录前驱
int dijkstra(int start, int end, vector<int>& pre) {
    vis.assign(N, false);
    dis.assign(N, INF);
    pre.assign(N, -1);
    dis[start] = 0;

    for (int i = 0; i < n; i++) {
        int temp = -1;
        for (int j = 0; j < n; j++) {
            if (!vis[j] && (temp == -1 || dis[j] < dis[temp])) temp = j;
        }
        if (temp == -1 || dis[temp] == INF) break;   // 剩下的都不可达
        vis[temp] = true;

        for (int j = 0; j < n; j++) {
            if (!vis[j] && g[temp][j] != INF && dis[temp] + g[temp][j] < dis[j]) {
                dis[j] = dis[temp] + g[temp][j];
                pre[j] = temp;
            }
        }
    }
    return dis[end];
}

// 由 pre 数组还原路径
vector<int> getpath(int start, int end, vector<int>& pre) {
    vector<int> path;
    for (int i = end; i != -1; i = pre[i]) path.push_back(i);
    reverse(path.begin(), path.end());
    return path;
}

//读取站点线路文件
bool Read_Stations_file()
{
    ifstream fin("Stations.txt");

    if (!fin)
    {
        cout << "站点文件打开失败，请检查路径！" << endl;
        return false;
    }

    stations.clear();

    Station s;

    int num;  // 当前站点所属线路的数量

    while (fin >> s.id >> num)
    {
        s.line.clear();

        for (int i = 0; i < num; i++)
        {
            int x;
            if (!(fin >> x))
                return false;

            s.line.push_back(x);
        }

        stations.push_back(s);
    }

    fin.close();

    return !stations.empty();
}

//读取站点文件
bool Read_Edges_file(){
    ifstream fin("Edges.txt");
    if(!fin)
    {
        cout <<"边表文件打开失败，请检查路径！" << endl;
        return false;
    }
    edges.clear();

    Edge e;

    while(fin >> e.from >> e.to >> e.distance >> e.line)
    {
        edges.push_back(e);
    }
    fin.close();
    
    return true;
}

//换乘路线
void Print_path(vector<int>& path)
{
    // 防止路径为空
    if (path.empty())
        return;

    // 起点与终点相同
    if (path.size() == 1)
    {
        cout << "已经到达目标站点" << endl;
        cout << "换乘次数：0次" << endl;
        return;
    }

    int transfer = 0;  // 换乘次数

    // 获取第一段路所属的线路
    int last_line = Line[path[0]][path[1]];

    cout << "乘坐" << last_line << "号线：";
    cout << path[0];

    // 遍历路径上的每一条边
    for (int i = 0; i < path.size() - 1; i++)
    {
        int u = path[i];
        int v = path[i + 1];

        // 获取当前区间所属线路
        int current_line = Line[u][v];

        // 判断是否需要换乘
        if (current_line != last_line)
        {
            transfer++;

            cout << endl;

            cout << "在" << u << "号站换乘"
                 << current_line << "号线" << endl;

            cout << "乘坐" << current_line << "号线：";
            cout << u;

            last_line = current_line;
        }

        cout << " -> " << v;
    }

    cout << endl;
    cout << "换乘次数：" << transfer << "次" << endl;
}




void Planning(vector<vector<int>>& graph, int start, int num, vector<int>& end,int &sum_dis) {
    if (num <= 0) return;

    vector<vector<int>> temp;   // {距离, 终点, end数组下标}
    vector<vector<int>> pre_save;
    for (int i = 1; i <= num; i++) {
        if (!tag1[end[i]]) {
            vector<int> pre;
            int d = dijkstra(start, end[i], pre);
            temp.push_back({ d, end[i], i });
            pre_save.push_back(pre);
        }
    }
    if (temp.empty()) {
        cout << "所有终点都已访问完毕。" << endl;
        return;
    }

    int min_dis = INF, tag = -1, best_pos = -1;
    for (int k = 0; k < (int)temp.size(); k++) {
        if (temp[k][0] < min_dis) {
            min_dis = temp[k][0];
            tag = temp[k][1];
            best_pos = k;                  // 关键：记录在 pre_save 里的下标
        }
    }
    if (min_dis == INF) {
        cout << "没有可达的终点了！" << endl;
        return;
    }
    tag1[tag] = true;   // 标记的是“顶点”，不是 end 数组的下标

    vector<int> best_path = getpath(start, tag, pre_save[best_pos]);

    cout << "从顶点 " << start << " 到顶点 " << tag
        << " 的最短距离是 " << min_dis << endl;
    cout << "路径: ";
    for (int node : best_path) cout << node << " ";

    cout << endl;
    Print_path(best_path);//输出换乘信息
    sum_dis+=min_dis;
    Planning(graph, tag, num, end,sum_dis);   // 以当前终点为新起点继续
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    if (!Read_Stations_file() || ！Read_Edgs_file())
        return 0;

    Init_graph();//构造邻接矩阵

    int start;
   
    cout << "请输入起点顶点: ";
    if (!(cin >> start)) return 0;

    fill(tag1.begin(), tag1.end(), false);

    cout << "请输入各个终点(以 -1 结束): ";
    int x, num = 0;
    vector<int> end;
    end.push_back(-1);
    while (cin >> x && x != -1) {
        num++;
        end.push_back(x);
    }
    if (num == 0) {
        cout << "没有输入终点。" << endl;
        return 0;
    }
    tag1[start] = true;
    int sum_dis=0;
    Planning(g, start, num, end,sum_dis);
    cout << "The total distance is: " << sum_dis << endl;
    return 0;
}
