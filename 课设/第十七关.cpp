#include<bits/stdc++.h>
#include <stdlib.h>
#include <string>
#define MVNum 34                           //最大顶点数
#define ERROR 0
#define MAX 9999
using namespace std;
//string MAX="9999";
typedef struct
{
    string vexs[MVNum];               	//顶点表
    int arcs[MVNum][MVNum];            	//邻接矩阵
    int vexnum;                        	//图的总顶点数
    int arcnum;                        	//图的总边数
}Graph;
struct Plant
{
	//植物信息定义 
	string name;										//植物名称 
	string sname;										//学名
	string place[100];									//分布地 
	string detail;										//详情描述 
};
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
void InitGraph(Graph &G)
{
	G.vexnum=34;		//34个省级行政单位
	string place[]={"北京","上海","天津","重庆","内蒙古","广西","西藏","宁夏","新疆","香港","澳门","河北","山西","辽宁","吉林","黑龙江","江苏","浙江","安徽","福建","江西","山东","河南","湖北","湖南","广东","海南","四川","贵州","云南","陕西","甘肃","青海","台湾"};
    for(int i=0;i<G.vexnum;i++)
		G.vexs[i]=place[i];
	for(int i=0;i<MVNum;i++)
	{
		for(int j=0;j<MVNum;j++)
		{
			G.arcs[i][j]=MAX;
		}
	 } 
}
void CreateGraph(Graph &G,string filename)
{//采用邻接矩阵表示法，读distance.txt，创建有向图G
 //读distance.txt时要使用filename参数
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
int Dijkstra(Graph G,string v1,string v2)
{//利用Dijkstra算法求v1到v2的最短路径并返回路径长度
    int v0=LocateVex(G,v1);
    int v3=LocateVex(G,v2);
    //cout<<"v3: "<<v3<<endl;
	int n=G.vexnum;//顶点个数 
	bool S[MVNum];//是否已经是最短路径了 
	int Path[MVNum];//到最短路径上v1的直接前驱顶点序号 
	int D[MVNum]; //路径长度 
	int v;
    for(v=0;v<n;v++)
    {
    	S[v]=false;
    	D[v]=G.arcs[v0][v];
    	if(D[v]<MAX)
    		Path[v]=v0;
    	else
    		Path[v]=-1;
	}
	S[v0]=true;
	D[v0]=0;
	for(int i=1;i<n;i++)
	{
		int min=MAX;
		for(int w=0;w<n;w++)
		{
			if(!S[w]&&D[w]<min)
			{
				v=w;
				min=D[w];
			}
		}
		S[v]=true;
		for(int w=0;w<n;w++)
		{
			if(!S[w]&&(D[v]+G.arcs[v][w]<D[w]))
			{
				D[w]=D[v]+G.arcs[v][w];
				Path[w]=v;
			}
		 } 
	}
	//cout<<D[v3]<<endl;
	return D[v3];
}
int GetDistribution(string name,string distribution[],string filename)
{//使用filename读取plant.txt文件
 //根据传入的植物名，得到植物分布地distribution，并返回分布地数量
	ifstream is;
	is.open(filename.c_str());
	string line;
	string s;
	int flag=0;
	int placenum=0;
	//LinkList r=L;
	while(getline(is,line))
	{
		Plant temp;
		stringstream ss(line);
		string s;
		flag=0;
		while(getline(ss,s,'#'))
		{
			if(flag==0) 
			{
				if(s!=name)
					break;
				else
					temp.name=s;
			}
			
			if(flag==1) temp.sname=s;
			if(flag==2) 
			{
				stringstream ssplace(s);
				string place;
				while(getline(ssplace,place,'@'))
				{
					distribution[placenum]=place;
					placenum++;
				}
			}
			if(flag==3) temp.detail=s;
			flag++;
		}
	}
	return placenum;
}
void show(Graph G)
{
	string vexs[MVNum];               	//顶点表
    int arcs[MVNum][MVNum];            	//邻接矩阵
    int vexnum;                        	//图的总顶点数
    int arcnum;
//	cout<<"vexs: "<<endl;
//	for(int i=0;i<MVNum;i++)
//	cout<<G.vexs[i]<<" ";
//	cout<<endl;
	cout<<"arcs: "<<endl;
	for(int i=0;i<MVNum;i++)
	{
		for(int j=0;j<MVNum;j++)
		cout<<G.arcs[i][j]<<" ";
		cout<<endl;
	}
	cout<<"vexnum: "<<G.vexnum<<endl;
	cout<<"arcnum: "<<G.arcnum<<endl;
}
int main()
{
    string name,place;      //植物名称name和目的省份place
    Graph G;
    InitGraph(G);
    CreateGraph(G,"distance.txt");	//路径需改为自己的本地路径
    //show(G);
    while(cin>>name>>place){
    	if(name=="0"&&place=="0")
    		break;
    	string distribution[34];
		int placenum=GetDistribution(name,distribution,"plant.txt");
		//cout<<placenum<<endl;
		int min_d=99999;
		string start_place;
		int flag=1;
    	for(int i=0;i<placenum;i++)
		{
    		if(distribution[i]==place){
    			cout<<"该省份已存在，无需移植"<<endl;
    			flag=0;break;
    		}
    		//利用Dijkstra算法求v1到v2的最短路径并返回路径长度
    		int d=Dijkstra(G,distribution[i],place);
    		if(d<min_d)
			{
    			min_d=d;
    			start_place=distribution[i];
    		}
    	}
    	if(flag==1)
    		cout<<start_place<<" "<<min_d<<endl;
	}
    return 0;
}

