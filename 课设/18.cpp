#include<bits/stdc++.h>
#define MVNum 34                           //最大顶点数
#define ERROR 0
using namespace std;

typedef struct {
	string vexs[MVNum];               	//顶点表
	int arcs[MVNum][MVNum];            	//邻接矩阵
	bool gt[MVNum][MVNum];
	int vexnum;                        	//图的总顶点数
	int arcnum;                        	//图的总边数
} Graph;

Graph all_grp;
int length_mx;
int st_in, ed_in;

struct node {
	int way[MVNum];
	bool lt[MVNum];
	int line, len;
};

vector <node> v;

int LocateVex(Graph G, string u) 
{
	//存在则返回u在顶点表中的下标，否则返回ERROR
	for (int i = 0; i < 34; i++) {
		if (G.vexs[i] == u) {
			return i;
		}
	}
	return -1;
}
string OrigialVex(Graph G, int u) {
	//存在则返回顶点表中下标为u的元素
	if (u >= 0 && u <= 33) {
		return G.vexs[u];
	}
}
void InitGraph(Graph &G) {
	G.vexnum = 34;		//34个省级行政单位
	string place[] = {"北京", "上海", "天津", "重庆", "内蒙古", "广西", "西藏", "宁夏", "新疆", "香港", "澳门", "河北", "山西", "辽宁", "吉林", "黑龙江", "江苏", "浙江", "安徽", "福建", "江西", "山东", "河南", "湖北", "湖南", "广东", "海南", "四川", "贵州", "云南", "陕西", "甘肃", "青海", "台湾"};
	for (int i = 0; i < G.vexnum; i++) {
		G.vexs[i] = place[i];
	}

}
void CreateGraph(Graph &G, string filename) {
	//采用邻接矩阵表示法，读distance.txt，创建有向图G
//读distance.txt时要使用filename参数
	memset(G.gt, 0, sizeof(G.gt));
	memset(G.arcs, 9999, sizeof(G.arcs));
	ifstream infile;
	infile.open(filename.c_str());
	string temline;
	while (getline(infile, temline)) {
		string st, ed;
		stringstream ss(temline);
		string s;
		int flag = 0;
		while (getline(ss, s, '#')) {
			if (flag == 0) st = s;
			if (flag == 1) ed = s;
			if (flag == 2) {
				G.arcs[LocateVex(G, st)][LocateVex(G, ed)] = stoi(s);
				G.arcs[LocateVex(G, ed)][LocateVex(G, st)] = stoi(s);
				G.gt[LocateVex(G, st)][LocateVex(G, ed)] = 1;
				G.gt[LocateVex(G, ed)][LocateVex(G, st)] = 1;
			}
			flag++;
		}
	}
}

void dfs(node dts) {
	if (dts.line > length_mx) {
		return ;
	}
	if (dts.way[dts.len] == ed_in) {
		v.push_back(dts);
		return ;
	}
	for (int i = 0; i < 34; i++) {
		if (!dts.lt[i] && all_grp.gt[dts.way[dts.len]][i]) {
			node ac = dts;
			ac.line = dts.line + all_grp.arcs[dts.way[dts.len]][i];
			ac.len++;
			ac.lt[i] = 1;
			ac.way[ac.len] = i;
			dfs(ac);
			
		}
	}
}

void FindWay(Graph G, string p1, string p2, int n) {
	//找到p1到p2所有长度小于n的路径并按路程从小到大输出
//若需用到递归函数或全局变量等请自行定义并合理调用

	length_mx = n;
	all_grp = G;
	st_in = LocateVex(G, p1);
	ed_in = LocateVex(G, p2);
	node dft;
	memset(dft.lt, 0, sizeof(dft.lt));
	memset(dft.way, 0, sizeof(dft.way));
	dft.len = 1;
	dft.lt[st_in] = 1;
	dft.way[1] = st_in;
	dft.line = 0;
	dfs(dft);
	
	auto cmp = [](node a, node b) {
		return a.line < b.line;
	};
	
	sort(v.begin(), v.end(), cmp);
	
	for(auto x : v) {
		for(int i = 1; i <= x.len; i++) {
			cout << OrigialVex(G, x.way[i]);
			if(i != x.len) {
				cout << " ";
			}
		}
		cout << endl;
	}
	
}

int main() {
	string p1, p2;      	//运输起点p1，终点p2
	int n;				//可接受的最长距离
	Graph G;
	InitGraph(G);
	CreateGraph(G, "distance.txt");	//路径需改为自己的本地路径
	cin >> p1 >> p2 >> n;
	FindWay(G, p1, p2, n);
	return 0;
}
