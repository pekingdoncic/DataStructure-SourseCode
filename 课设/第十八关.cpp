/*#include<bits/stdc++.h>
#include <iostream>
#include <sstream>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#define MVNum 34                           //最大顶点数
#define ERROR 0
#define MAX 9999
using namespace std;
typedef struct
{
    string vexs[MVNum];               	//顶点表
    int arcs[MVNum][MVNum];            	//邻接矩阵
    int vexnum;                        	//图的总顶点数
    int arcnum;                        	//图的总边数
}Graph;
//bool visited[MVNum];
int LocateVex(Graph G,string u)
{//存在则返回u在顶点表中的下标，否则返回ERROR
	for(int i=0;i<MVNum;i++)
	{
		if(u==G.vexs[i])
		return i;
	}
	return ERROR;
}
string OrigialVex(Graph G,int u)
{//存在则返回顶点表中下标为u的元素
	if(u<0||u>33)
		return "";
	else 
		return G.vexs[u];
}
void InitGraph(Graph &G){
	G.vexnum=34;		//34个省级行政单位
	string place[]={"北京","上海","天津","重庆","内蒙古","广西","西藏","宁夏","新疆","香港","澳门","河北","山西","辽宁","吉林","黑龙江","江苏","浙江","安徽","福建","江西","山东","河南","湖北","湖南","广东","海南","四川","贵州","云南","陕西","甘肃","青海","台湾"};
	for(int i=0;i<G.vexnum;i++)
	{
		G.vexs[i]=place[i];
	}
	for(int i=0;i<MVNum;i++)
	{
		for(int j=0;j<MVNum;j++)
		{
			if(i==j)
				G.arcs[i][j]=0;
			else
				G.arcs[i][j]=MAX;
		}
	 } 
}
void CreateGraph(Graph &G, string filename)
{//采用邻接矩阵表示法，读distance.txt，创建有向图G
 //读distance.txt时要调用filename参数
	ifstream is;
	if(!is)
		exit(0);
	is.open(filename.c_str());
	string line;
	while(getline(is,line))
	{
		int flag=0;
		stringstream ss(line);
		string s;
		int hang;
		int lie;
		while(getline(ss,s,'#'))
		{
			if(flag==0)
			{
				hang=LocateVex(G,s);
			}
			if(flag==1)
			{
				lie=LocateVex(G,s);
			}
			if(flag==2)
			{
				//cout<<"s: "<<s<<endl;
			int num=atoi(s.c_str());
		//	cout<<"num: "<<num<<endl;
			G.arcs[hang][lie]=num;
//			G.arcs[lie][hang]=num;
			//cout<<G.arcs[hang][lie]<<" "<<G.arcs[lie][hang]<<endl;
			G.arcnum++;
			}
			flag++; 
		}
	}
}


bool visited[MVNum];//存一条路径,为什么用vector而不是stack,原因是中间我们要进行输出vector的全部内容vector<string>onePath;
int onePathDistance;
vector < pair<string, int> > allPath;
vector < string > onePath;

bool compare(pair<string,int>pl,pair<string, int>p2)
{
	return pl. second < p2. second;
}
	
void DFS(Graph G,int locV1,int locV2,int n)
{
	if (onePathDistance > n)
		return;
	if (locV1== locV2)
	{//如果小于等于n就make成pair,放到al1Path中if onePathDistance <= n)
		if(onePathDistance<=n)
		{
			string all;
		for (int i = 0;i< onePath.size() ; i++)
		{
			all += onePath[i];
			all +=" ";
		}
		all =all+ 0rigialVex(G,locV2);
		pair<string, int>pathTemp(all, onePathDistance);
		allPath.push_back(pathTemp);
		}
		return;
	}
	int preOneDistance = onePathDistance;
	visited[locV1] = true;
	onePath.push_back(OrigialVex(G,locV1));//检查所有与IocV1相邻的点for (int w = 0;w< G.vexnum; w++)
	for(int w=0;w<G.vexnum;w++)
	{
		onePathDistance = preOneDistance;
		if (!visited[w] && G.arcs[locV1][w]< MAX)
		{
			onePathDistance += G.arcs[locV1][w];
			DFS(G,w,locV2,n);
		}
	}
	visited[locV1] = false;
	onePath.pop_back();
}
void FindWay(Graph G,string p1,string p2,int n)
{
	int start=LocateVex(G,p1);
	int end=LocateVex(G,p2);
	onePathDistance=0;
	DFS(G,start,end,n);
	sort(allPath.begin(),allPath.end(),compare);
	auto it;
	for(auto it =allPath.begin() ; it!=allPath.end();it++)
	{
		cout<<(*it).first<<endl;
	}
}
int main()
{
    string p1,p2;      	//运输起点p1，终点p2
    int n;				//可接受的最长距离
    Graph G;
    InitGraph(G);
    CreateGraph(G,"distance.txt");	//路径需改为自己的本地路径
    cin>>p1>>p2>>n;
    FindWay(G,p1,p2,n);
    return 0;
}
//int row, column;
//int i, j;
//int pathOrder = 0;  //记录到当前找到的路径个数 
//int startPoint, endPoint;
//int path[1000], visited[1000] = { 0 };
//int pathNumber = 0;
//
//int first(Graph G,int n)
//{
//	for (i = 0; i < row*column; i++)
//	{
//		if (G.arcs[n][i] == 1)
//			return i;
//	}
//	//printf("起点为故障点，请输入一个不为故障点的起点\n");
//	return 0;
//}
// 
// 
////
////返回第n个节点相邻的点的个数
//// 
//int sumCount(Graph G,int n)
//{
//	int count = 0;
//	for (i = 0; i < row*column; i++)
//	{
//		if (G.arcs[n][i] == 1)
//			count++;
//	}
//	return count;
//}
// 
// 
////
////返回第n个节点相连的比now节点序号大的节点,
////
//int next(Graph G,int n, int now)
//{
//	for (i = now + 1; i < row*column; i++)
//	{
//		if (G.arcs[n][i] == 1)
//			return i;
//	}
//	return 1000;  //当找不到节点n的下一个节点，返回1000
//}
// 
// 
////
////DFS寻找所有路径 
////count为从起点到当前节点经过的节点数,pathNumber为寻找到的路径条数 
//void DFS(Graph G,int nowPoint, int count)
//{
//	visited[nowPoint] = 1;
//	path[count++] = nowPoint;
//	if (nowPoint == endPoint && (count) >= 1)
//	{
//		pathNumber++;
//		printf("这两个城市间第%d条简单路径为: ", pathNumber);
//		for (i = 0; i < (count)-1; i++)
//		{
//			printf("%d-->", path[i] + 1);
//		}
//		printf("%d\n", path[(count)-1] + 1);
//	}
//	else
//	{
//		int k;
//		for (k = first(G,nowPoint); k < row*column; k = next(G,nowPoint, k))
//		{
//			if (visited[k] == 0)
//				DFS(G,k, count);
//		}
//	}
//	visited[nowPoint] = 0;  //算法关键，回溯，将访问过状态变为未访问状态 
//	(count)--;
//	return;
//}
////void DFS(Graph G,int v)
////{
////	visited[v]=true;
////	for(int w=0;w<G.vexnum;w++)
////	{
////		if((G.arcs[v][w]!=0)&&(!visited[w])
////			DFS(G,w);
////	}
////}
//void FindWay(Graph G,string p1,string p2,int n)
//{//找到p1到p2所有长度小于n的路径并按路程从小到大输出
// //若需用到递归函数或全局变量等请自行定义并合理调用
// 	//int startPoint, endPoint;
// 	row=column=MVNum;
// 	int count = 0, pathNumber = 0;
//	startPoint=LocateVex(G,p1);
//	endPoint=LocateVex(G,p2);
//	startPoint--;
//	endPoint--;
//	DFS(G,startPoint,count);
//}
*/
#include<bits/stdc++.h>
#include <map>
#include <stdlib.h>
#include <string>
#define MVNum 34                           //最大顶点数
#define ERROR 0
#define MAX 9999
using namespace std;

typedef struct
{
    string vexs[MVNum];               	//顶点表
    int arcs[MVNum][MVNum];            	//邻接矩阵
    int vexnum;                        	//图的总顶点数
    int arcnum;                        	//图的总边数
}Graph;
int LocateVex(Graph G,string u)
{//存在则返回u在顶点表中的下标，否则返回ERROR
	for(int i=0;i<MVNum;i++)
	{
		if(u==G.vexs[i])
		return i;
	}
	return ERROR;
}
string OrigialVex(Graph G,int u)
{//存在则返回顶点表中下标为u的元素
	if(u<0||u>33)
		return "";
	else 
		return G.vexs[u];
}
void InitGraph(Graph &G){
	G.vexnum=34;		//34个省级行政单位
	string place[]={"北京","上海","天津","重庆","内蒙古","广西","西藏","宁夏","新疆","香港","澳门","河北","山西","辽宁","吉林","黑龙江","江苏","浙江","安徽","福建","江西","山东","河南","湖北","湖南","广东","海南","四川","贵州","云南","陕西","甘肃","青海","台湾"};
	for(int i=0;i<G.vexnum;i++)
	{
		G.vexs[i]=place[i];
	}
	for(int i=0;i<MVNum;i++)
	{
		for(int j=0;j<MVNum;j++)
		{
//			if(i==j)
//				G.arcs[i][j]=0;
//			else
				G.arcs[i][j]=MAX;
//				cout<<i<<" "<<j<<endl;
//				cout<<G.arcs[i][j]<<endl;
		}
	 } 
}
void CreateGraph(Graph &G, string filename)
{//采用邻接矩阵表示法，读distance.txt，创建有向图G
 //读distance.txt时要调用filename参数
	ifstream is;
	if(!is)
		exit(0);
	is.open(filename.c_str());
	string line;
	while(getline(is,line))
	{
		int flag=0;
		stringstream ss(line);
		string s;
		int hang;
		int lie;
		while(getline(ss,s,'#'))
		{
			if(flag==0)
			{
				hang=LocateVex(G,s);
			}
			if(flag==1)
			{
				lie=LocateVex(G,s);
			}
			if(flag==2)
			{
				//cout<<"s: "<<s<<endl;
			int num=atoi(s.c_str());
		//	cout<<"num: "<<num<<endl;
			G.arcs[hang][lie]=num;
			G.arcs[lie][hang]=num;
			//cout<<G.arcs[hang][lie]<<" "<<G.arcs[lie][hang]<<endl;
			G.arcnum++;
			}
			flag++; 
		}
	}
}
bool visited[MVNum];//访问标志数组 初值为false
map<int, string>graph;//int与string之间的映射   因为map可以自动排序
//从源地到目的地的路径搜索
void DFS(Graph G,string path,int start,int end,int length,int n)//path:路径；length:路径长度
{
	if (length > n)
		return;
	if (start ==end)
	{
		graph[length]=path;
		return;
	}
	for (int i = 0; i < MVNum; i++)
	{
		if (i!= start&&!visited[i]&& G.arcs[start][i]!=MAX)
		{
			visited[i] = true;
			path+=" "+ OrigialVex(G, i);
			length+= G.arcs[start][i];
			DFS(G, path, i, end,length, n);
			visited[i] = false;
		}
	}
}

void FindWay(Graph G,string p1,string p2,int n)
{//找到p1到p2所有长度小于n的路径并按路程从小到大输出
 //若需用到递归函数或全局变量等请自行定义并合理调用
	int loc1 = LocateVex(G, p1);
	int loc2 = LocateVex(G, p2);
	visited[loc1] = true;//访问
	DFS(G, p1 + " ", loc1, loc2,0, n);
	for (auto it = graph.begin(); it != graph.end(); it++) 
	{
		cout << it->second << endl;//显示map中存储的值而非key 
	}
}
int main() 
{
	string p1, p2;      	//运输起点p1，终点p2
	int n;				//可接受的最长距离
	Graph G;
	InitGraph(G);
	CreateGraph(G, "distance.txt");	//路径需改为自己的本地路径
	for(int i=0;i<MVNum;i++)
	{
		for(int j=0;j<MVNum;j++)
		{
			cout<<G.arcs[i][j]<<" ";
		}
		cout<<endl;
	}
	cin >> p1 >> p2 >> n;
//	cout<<"1"<<endl;
	FindWay(G, p1, p2, n);
	return 0;
}
