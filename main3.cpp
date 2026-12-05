#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <unordered_map>
#include<queue>
#include<string>
#include <iomanip>      //用来固定两位小数
#include <cctype>
#include <cstdlib>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif
using namespace std;

#define N 501
#define INF 0x3f3f3f3f

int n = 0;
double sum_time = 0;
vector<bool> vis(N, false);
vector<int> dis(N, INF);
vector<vector<int>> g(N, vector<int>(N, INF));//定义边的邻接矩阵
vector<vector<int>> Line;//定义线路的邻接矩阵
vector<bool> tag1(N, false);

// ================= 站名哈希表：把三个文件串起来 =================
// Station_names.txt 给出 名称 -> 编号；Stations.txt / Edges.txt 里的数据都按编号存放。
// 有了这两张表，用户输入中文站名就能换成编号，再走原来的最短路。
unordered_map<string,int> mp;                     // 中文全名 -> 站点编号
unordered_map<string, vector<int>> shortIndex;    // 去掉“（…号线）”的短名 -> 若干编号

struct Station
{
    int id;//站点编号
    vector<int> line;//站点属于哪几个线路
    string name;      // 新增：中文站名（来自 Station_names.txt）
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
struct Leg {
    int from, to;
    vector<int> dpath;     // 这一段距离最优的路径
};
vector<Leg> legs;          // Planning 沿途记录，最后统一打印
// ================= 新增：时间权值 =================
const double SPEED_KMH    = 40.0;   // 列车平均运行速度 km/h，可改
const double TRANSFER_MIN = 5.0;    // 每次换乘 5 分钟，可改
// 距离单位是“百米”：1 百米 = 0.1 km
// 区间用时(分钟) = 距离(百米) × 0.1 / 速度 × 60 = 距离 × 6 / 速度
double rideTime(int dist) { return dist * 6.0 / SPEED_KMH; }

struct Link { int to, dist, line; };   // line 是压缩后的线路号
vector<vector<Link>> adj;              // 带线路号的邻接表
unordered_map<int,int> lineMap;       // 线路号 1..5 -> 0..4
int L = 0;                            // 线路总数

int getLineId(int raw) {
    auto it = lineMap.find(raw);
    if (it != lineMap.end()) return it->second;
    lineMap[raw] = L;
    return L++;
}

void Init_time_graph() {
    adj.assign(n, vector<Link>());
    for (const Edge& e : edges) {
        int l = getLineId(e.line);
        adj[e.from].push_back({ e.to, e.distance, l });
        adj[e.to].push_back({ e.from, e.distance, l });
    }
}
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

// ================= 站名处理：把名称和编号用哈希表关联起来 =================
// 去掉站名末尾的“（…号线）”，得到口语里的短名，例如：
// 上海火车站（3/4号线） -> 上海火车站
string BaseName(const string& s) {
    size_t p = s.rfind("（");          // 全角左括号，UTF-8 下是 3 个字节
    if (p != string::npos && p > 0) return s.substr(0, p);
    return s;
}

// 用户可能用半角括号、多打空格，这里统一成和文件一致的写法
string NormalizeName(string s) {
    size_t p;
    while ((p = s.find('(')) != string::npos) s.replace(p, 1, "（");
    while ((p = s.find(')')) != string::npos) s.replace(p, 1, "）");
    string t;
    for (char c : s) {                 // 站名里不会有空格，直接全删
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') continue;
        t.push_back(c);
    }
    return t;
}

// 编号 -> 全名；万一没读到名字就退回“X号站”
string FullName(int id) {
    if (id >= 0 && id < (int)stations.size() && !stations[id].name.empty())
        return stations[id].name;
    return to_string(id) + "号站";
}

// 编号 -> 短名，用于换乘指引里紧凑地显示
string ShortName(int id) { return BaseName(FullName(id)); }

// 读 Station_names.txt：编号 \t 名称 \t 所属线路
bool Read_Names_file()
{
    ifstream fin("Station_names.txt");
    if (!fin)
    {
        cout << "站名文件打开失败，将只能输入站点编号。" << endl;
        return false;
    }

    mp.clear();
    shortIndex.clear();
    for (auto& st : stations) st.name.clear();

    string line;
    int cnt = 0;
    bool first = true;

    while (getline(fin, line))
    {
        if (!line.empty() && line.back() == '\r') line.pop_back();   // 兼容 CRLF

        if (first)                                                   // 去 BOM（如果有）
        {
            first = false;
            if (line.size() >= 3 &&
                (unsigned char)line[0] == 0xEF &&
                (unsigned char)line[1] == 0xBB &&
                (unsigned char)line[2] == 0xBF)
                line.erase(0, 3);
        }

        if (line.empty()) continue;
        if (line[0] < '0' || line[0] > '9') continue;                 // 跳过表头

        size_t t1 = line.find('\t');
        if (t1 == string::npos) continue;
        size_t t2 = line.find('\t', t1 + 1);

        int id = atoi(line.substr(0, t1).c_str());
        string name = line.substr(t1 + 1,
                                  t2 == string::npos ? string::npos : t2 - t1 - 1);

        if (name.empty()) continue;
        if (id < 0 || id >= (int)stations.size()) continue;

        stations[id].name = name;             // 编号 -> 名称
        mp[name] = id;                        // 名称 -> 编号（精确匹配）
        shortIndex[BaseName(name)].push_back(id);   // 短名 -> 若干编号
        cnt++;
    }

    fin.close();

    if (cnt == 0)
    {
        cout << "站名文件里没有读到有效数据，将只能输入站点编号。" << endl;
        return false;
    }
    return true;
}

// 只输了一部分名字时的兜底：返回所有以 key 开头的站点，例如“一大会址”
vector<int> PrefixHits(const string& key)
{
    vector<int> hits;
    for (int i = 0; i < (int)stations.size(); i++)
    {
        if (stations[i].name.empty()) continue;
        if (stations[i].name.compare(0, key.size(), key) == 0)
            hits.push_back(i);
    }
    return hits;
}

// 一个名字命中多个站点时，列出来让用户选序号
int ChooseStation(const string& raw, const vector<int>& ids)
{
    if (ids.size() > 20)
    {
        cout << "“" << raw << "”匹配到 " << ids.size()
             << " 个站点，请输入更完整的名称。" << endl;
        return -1;
    }

    cout << "“" << raw << "”对应 " << ids.size() << " 个站点，请选择：" << endl;
    for (size_t i = 0; i < ids.size(); i++)
        cout << "  " << (i + 1) << ". " << FullName(ids[i])
             << "（编号 " << ids[i] << "）" << endl;
    cout << "请输入序号(1-" << ids.size() << ")：";

    int c;
    while (cin >> c)
    {
        if (c >= 1 && c <= (int)ids.size()) return ids[c - 1];
        cout << "序号无效，请重新输入(1-" << ids.size() << ")：";
    }
    return -1;
}

// 把用户输入的一个词解析成站点编号；返回 -1 表示没找到
int ResolveStation(const string& raw)
{
    string key = NormalizeName(raw);
    if (key.empty()) return -1;

    // 1) 允许直接输入编号，兼容原来的用法
    bool numeric = true;
    for (char c : key)
        if (!isdigit((unsigned char)c)) { numeric = false; break; }

    if (numeric)
    {
        int id = atoi(key.c_str());
        return (id >= 0 && id < (int)stations.size()) ? id : -1;
    }

    // 2) 全名精确匹配（哈希表 O(1)）
    auto it = mp.find(key);
    if (it != mp.end()) return it->second;

    // 3) 短名匹配，例如只输“上海火车站”
    auto it2 = shortIndex.find(BaseName(key));
    if (it2 != shortIndex.end())
    {
        const vector<int>& ids = it2->second;
        if (ids.size() == 1) return ids[0];
        return ChooseStation(raw, ids);          // 同名不同编号，让用户选
    }

    // 4) 前缀兜底，例如“一大会址” -> 一大会址·黄陂南路 / 一大会址·新天地
    vector<int> hits = PrefixHits(key);
    if (hits.empty()) return -1;
    if (hits.size() == 1) return hits[0];
    return ChooseStation(raw, hits);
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
    cout << FullName(path[0]);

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

            cout << "在" << FullName(u) << "换乘"
                 << current_line << "号线" << endl;

            cout << "乘坐" << current_line << "号线：";
            cout << FullName(u);

            last_line = current_line;
        }

        cout << " -> " << FullName(v);
    }

    cout << endl;
    cout << "换乘次数：" << transfer << "次" << endl;
}

// ---------- 一条路径的距离 / 换乘次数 / 用时 ----------
int PathDistance(const vector<int>& path) {
    int s = 0;
    for (size_t i = 0; i + 1 < path.size(); i++) s += g[path[i]][path[i+1]];
    return s;
}

int PathTransfers(const vector<int>& path) {
    if (path.size() < 2) return 0;
    int t = 0, last = Line[path[0]][path[1]];
    for (size_t i = 1; i + 1 < path.size(); i++) {
        int cur = Line[path[i]][path[i+1]];
        if (cur != last) { t++; last = cur; }
    }
    return t;
}

double PathTime(const vector<int>& path) {
    return rideTime(PathDistance(path)) + TRANSFER_MIN * PathTransfers(path);
}
// 生成换乘指引：坐X号线到某站换Z号线
string TransferGuide(const vector<int>& path) {
    if (path.size() < 2) return "无需乘车";

    string s;
    int last = Line[path[0]][path[1]];          // 第一段坐的线路
    s += "坐" + to_string(last) + "号线";

    bool any = false;
    for (size_t i = 1; i + 1 < path.size(); i++) {
        int cur = Line[path[i]][path[i + 1]];
        if (cur != last) {                       // 线路变了 = 要换乘
            s += "到" + ShortName(path[i]) + "换" + to_string(cur) + "号线  ";
            last = cur;
            any = true;
        }
    }
    if (!any) s += "直达";                       // 全程同一条线
    return s;
}
// 上海地铁票价：0-6 公里 3 元；6 公里以上每 10 公里加 1 元，不足 10 公里按 10 公里计
// 距离单位是“百米”：6 km = 60，10 km = 100
int MetroFare(int dist) {
    if (dist <= 0)   return 0;
    if (dist <= 60)  return 3;                      // 起步价
    return 3 + (dist - 60 + 99) / 100;              // 向上取整
}
// ---------- 时间最短路：状态 = (站点, 当前线路) ----------
// 返回最短用时(分钟)，path 存站点序列，transfers 换乘次数；不可达返回 -1
double TimeDijkstra(int start, int end, vector<int>& path, int& transfers) {
    path.clear(); transfers = 0;
    if (start < 0 || start >= n || end < 0 || end >= n) return -1;
    if (start == end) { path.push_back(start); return 0; }
    if (L == 0) return -1;

    const double TINF = 1e18;
    vector<vector<double>> td(n, vector<double>(L, TINF));
    vector<vector<int>> preU(n, vector<int>(L, -1));
    vector<vector<int>> preL(n, vector<int>(L, -1));

    typedef pair<double,int> PDI;
    priority_queue<PDI, vector<PDI>, greater<PDI>> pq;

    // 起点：所有经过起点的线路，用时 0（上车不算换乘）
    for (const Link& a : adj[start]) {
        if (td[start][a.line] > 0) {
            td[start][a.line] = 0;
            pq.push(PDI(0.0, start * L + a.line));
        }
    }

    while (!pq.empty()) {
        double d = pq.top().first;
        int id = pq.top().second; pq.pop();
        int u = id / L, l = id % L;
        if (d > td[u][l] + 1e-9) continue;

        for (const Link& a : adj[u]) {
            if (a.line == l) {                    // 同线路继续坐：只加运行时间
                double nd = d + rideTime(a.dist);
                if (nd < td[a.to][a.line] - 1e-9) {
                    td[a.to][a.line] = nd;
                    preU[a.to][a.line] = u;
                    preL[a.to][a.line] = l;
                    pq.push(PDI(nd, a.to * L + a.line));
                }
            } else {                              // 本站换乘：+5 分钟
                double nd = d + TRANSFER_MIN;
                if (nd < td[u][a.line] - 1e-9) {
                    td[u][a.line] = nd;
                    preU[u][a.line] = u;
                    preL[u][a.line] = l;
                    pq.push(PDI(nd, u * L + a.line));
                }
            }
        }
    }

    double best = TINF; int bestL = -1;
    for (int l = 0; l < L; l++)
        if (td[end][l] < best) { best = td[end][l]; bestL = l; }
    if (bestL == -1) return -1;

    // 回溯站点序列
    vector<int> rev;
    int u = end, l = bestL;
    while (u != start) {
        int pu = preU[u][l], pl = preL[u][l];
        if (pu == -1) { path.clear(); return -1; }

        if (pu == u) {              // 换乘：站不动、只换线路，不记录站点
            transfers++;
            l = pl;
        } else {                    // 坐车：退回一站，这时才记录站点
            rev.push_back(u);
            u = pu;
            l = pl;
        }
    }
    rev.push_back(start);
    reverse(rev.begin(), rev.end());
    path = rev;
    return best;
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
    // 只记录这一段，打印留到最后统一做
    Leg L;
    L.from  = start;
    L.to    = tag;
    L.dpath = best_path;
    legs.push_back(L);
    sum_dis += min_dis;
    Planning(graph, tag, num, end,sum_dis);   // 以当前终点为新起点继续
}
void Print_result() {
    if (legs.empty()) return;
    cout << fixed << setprecision(2);

    // ---------- 方案一：距离最短 ----------
    cout << "\n========== 距离最短方案 ==========\n";
    int tdis = 0, ttf = 0;
    double ttime = 0;
    for (const Leg& L : legs) {
        int d = PathDistance(L.dpath);
        double t = PathTime(L.dpath);
        int k = PathTransfers(L.dpath);
        cout << FullName(L.from) << " -> " << FullName(L.to)
             << "   路程 " << d/10.0 << "千米   用时 " << t << " 分钟   换乘 " << k << " 次   "<< TransferGuide(L.dpath)<<endl;
        tdis += d; ttime += t; ttf += k;
    }
    cout << "----------------------------------\n";
    cout << "合计   路程 " << tdis/10.0 << "千米   用时 " << ttime<< " 分钟   换乘 " << ttf << " 次   票价 " << MetroFare(tdis) << " 元" << endl;
    // ---------- 方案二：时间最短 ----------
    cout << "\n========== 时间最短方案 ==========\n";
    int tdis2 = 0, ttf2 = 0;
    double ttime2 = 0;
    for (const Leg& L : legs) {
        vector<int> tpath;
        int k = 0;
        double t = TimeDijkstra(L.from, L.to, tpath, k);
        int d = PathDistance(tpath);
        cout << FullName(L.from) << " -> " << FullName(L.to)
             << "   路程 " << d/10.0 << "千米   用时 " << t << " 分钟   换乘 " << k << " 次   "<< "   " << TransferGuide(tpath)<<endl;
        tdis2 += d; ttime2 += t; ttf2 += k;
    }
    cout << "----------------------------------\n";
    cout << "合计   路程 " << tdis2/10.0 << "千米   用时 " << ttime2<< " 分钟   换乘 " << ttf2 << " 次   票价 " << MetroFare(tdis2) << " 元" << endl;
}
int main(){
    #ifdef _WIN32
        SetConsoleCP(CP_UTF8);        // 控制台按 UTF-8 读入中文
        SetConsoleOutputCP(CP_UTF8);  // 控制台按 UTF-8 输出中文
    #endif
        if (!Read_Stations_file()||!Read_Edges_file())
            return 0;
    Read_Names_file();                // 建 名称<->编号 的哈希表（失败也不影响用编号）
    Init_graph();//构造邻接矩阵
    Init_time_graph();

    string startToken;
    cout << "请输入起点站名（也可直接输入站点编号）: ";
    if (!(cin >> startToken)) return 0;

    int start = ResolveStation(startToken);
    if (start < 0) {
        cout << "没有找到站点：“" << startToken << "”" << endl;
        return 0;
    }
    cout << "起点：" << FullName(start) << "（编号 " << start << "）" << endl;

    fill(tag1.begin(), tag1.end(), false);

    cout << "请输入各个终点站名（空格分隔，以 -1 结束）: ";
    int num = 0;
    vector<int> end;
    end.push_back(-1);
    string tok;
    while (cin >> tok && tok != "-1") {
        int id = ResolveStation(tok);
        if (id < 0) {
            cout << "没有找到站点：“" << tok << "”，已跳过" << endl;
            continue;
        }
        num++;
        end.push_back(id);
    }
    if (num == 0) {
        cout << "没有输入终点。" << endl;
        return 0;
    }
    tag1[start] = true;
    int sum_dis=0;
    Planning(g, start, num, end,sum_dis);
    Print_result();
    return 0;
}
