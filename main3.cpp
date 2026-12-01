#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>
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
vector<vector<int>> g(N, vector<int>(N, INF));
vector<bool> tag1(N, false);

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

bool Read_file(vector<vector<int>>& graph) {
    ifstream fin("text.txt");
    if (!fin) {
        cout << "文件打开失败，请检查路径！" << endl;
        return false;
    }
    int temp, sum = 0;
    while (fin >> temp) sum++;
    if (sum == 0) {
        cout << "文件里没有数据！" << endl;
        return false;
    }
    n = (int)(sqrt((double)sum) + 0.5);
    cout << "读到 " << sum << " 个数，判定矩阵阶数 n = " << n << endl;

    fin.clear();
    fin.seekg(0);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fin >> temp;
            if (i == j) graph[i][j] = 0;
            else if (temp != 0) graph[i][j] = temp;
            else graph[i][j] = INF;
        }
    }
    fin.close();
    return true;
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
    sum_dis+=min_dis;
    Planning(graph, tag, num, end,sum_dis);   // 以当前终点为新起点继续
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    if (!Read_file(g)) return 0;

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
