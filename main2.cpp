#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

#define N 101
#define INF 0x3f3f3f3f

int n = 0;
vector<bool> vis(N, false);
vector<int> dis(N, INF);
vector<vector<int>> g(N, vector<int>(N, INF));
vector<bool> tag1(N, false);

// 返回最短距离，pre记录前驱节点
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

// 从pre数组还原路径
vector<int> getpath(int start, int end, vector<int>& pre) {
    vector<int> path;
    for (int i = end; i != -1; i = pre[i]) path.push_back(i);
    reverse(path.begin(), path.end());
    return path;
}

bool Read_file(vector<vector<int>>& graph) {
    ifstream fin(R"(C:\Users\LENOVO\Desktop\test(1).txt)");
    if (!fin) {
        cout << "Failed to open file, please check the path!" << endl;
        return false;
    }
    int temp, sum = 0;
    while (fin >> temp) sum++;
    if (sum == 0) {
        cout << "No data found in the file!" << endl;
        return false;
    }
    n = (int)(sqrt(sum));
    cout << "Read " << sum << " numbers, matrix order n = " << n << endl;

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

void Planning(vector<vector<int>>& graph, int start, int num, vector<int>& end) {
    if (num <= 0) return;

    vector<vector<int>> temp;   // {距离, 目标顶点, 在end数组中的索引}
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
        cout << "All destinations have been visited." << endl;
        return;
    }

    int min_dis = INF, tag = -1, best_pos = -1;
    for (int k = 0; k < (int)temp.size(); k++) {
        if (temp[k][0] < min_dis) {
            min_dis = temp[k][0];
            tag = temp[k][1];
            best_pos = k;                  // 关键：记录在pre_save中的索引
        }
    }
    if (min_dis == INF) {
        cout << "No reachable destinations left!" << endl;
        return;
    }
    tag1[tag] = true;   // 标记的是“顶点”，而不是end数组中的索引

    vector<int> best_path = getpath(start, tag, pre_save[best_pos]);

    cout << "The shortest distance from vertex " << start << " to vertex " << tag
        << " is " << min_dis << endl;
    cout << "Path: ";
    for (int node : best_path) cout << node << " ";
    cout << endl;

    Planning(graph, tag, num, end);   // 以当前终点为新起点继续规划
}

int main() {
    if (!Read_file(g)) return 0;

    int start;
    cout << "Please enter the starting vertex: ";
    if (!(cin >> start)) return 0;

    fill(tag1.begin(), tag1.end(), false);

    cout << "Please enter destinations (end with -1): ";
    int x, num = 0;
    vector<int> end;
    end.push_back(-1);
    while (cin >> x && x != -1) {
        num++;
        end.push_back(x);
    }
    if (num == 0) {
        cout << "No destinations entered." << endl;
        return 0;
    }
    tag1[start] = true;
    Planning(g, start, num, end);
    return 0;
}
