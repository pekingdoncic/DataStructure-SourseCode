#include<bits/stdc++.h>
#define MAXSIZE 6490
using namespace std;
struct Plant{											//植物信息定义 
	string name;										//名称 
	string sname;										//学名
	string place[100];									//分布地 
	string detail;										//详情描述 
};
typedef struct{            								//顺序表
	Plant *p;									
	int length; 										//顺序表长度
}SqList;

void InitList(SqList &L){   							
	//顺序表初始化
	L.p=new Plant [MAXSIZE+1];
	L.length=0;
}
void ListInsert(SqList &L,int i,Plant p){
	//在顺序表L中第i+1个位置插入新的植物p
	//注：p[0]闲置 
		for(int j=L.length-1;j>=i;j--)//注意结束条件！要非常小心！ 
	{
		L.p[j+1]=L.p[j];
	}
	L.p[i]=p;
	L.length++;
}
void ReadFile(SqList &L,string filename){
	//读取plant.txt文件，调用ListInsert函数将每条植物数据插入顺序表 
 	ifstream is;
	if(!is)
		exit(0);
	is.open(filename.c_str());
	string line;
	string s;
	int flag=0;
	int j=0;
	while(getline(is,line))
	{
		Plant temp;
		stringstream ss(line);
		string s;
		flag=0;
		while(getline(ss,s,'#'))
		{
			if(flag==0) temp.name=s;
			if(flag==1) temp.sname=s;
			if(flag==2) 
			{
				stringstream ssplace(s);
				string place;
				int placenum=0;
				while(getline(ssplace,place,'@'))
				{
					temp.place[placenum]=place;
					placenum++;
				}
				//temp.placenum=placenum;
			}
			if(flag==3) temp.detail=s;
			flag++;
		} 
		j++;
//		L.length=j;
		ListInsert(L,j,temp);
	}
	L.length=j;
	is.close();
}
void BubbleSort(SqList &L,int &cmpNum,int &movNum){
	//对顺序表L做冒泡排序
	//定义一个变量flag用来标记某一趟排序是否发生交换
	//注：p[0]闲置
	int m=L.length-1,flag=1;
	while((m>0)&&(flag==1))
	{
		flag=0;
		for(int j=1;j<=m;j++)
		{
			cmpNum++;
			if(L.p[j].sname>L.p[j+1].sname)
			{
				flag=1;
				L.p[0]=L.p[j];
				L.p[j]=L.p[j+1];
				L.p[j+1]=L.p[0];
				movNum+=3;
			}
		}
		m--;
	}
}
void show(SqList &L)
{
	for(int i=1;i<=L.length;i++)
	{
		cout<<L.p[i].sname<<endl;
	}
}
int main()
{
	SqList L;
	InitList(L);
	string filename="plant.txt";
	ReadFile(L,filename);
	int cmpNum=0;
	int movNum=0;		
	BubbleSort(L,cmpNum,movNum);
	int flag;
	cin>>flag;
	if(flag==1){
		cout<<"总的关键字比较次数KCN为："<<cmpNum<<endl;
		cout<<"总的记录移动次数RMN为："<<movNum<<endl;	
	} 
	//show(L);
	int pos[3]={1,2,3};
	for(int k=0;k<3;k++){
		int i=pos[k];
		cout<<"输出顺序表中下标为"<<i<<"的植物信息"<<endl;
		cout<<"名称："<<L.p[i].name<<endl; 
		cout<<"学名："<<L.p[i].sname<<endl;
		cout<<"分布地：" ;
		for(int j=0;j<100;j++)
			if(L.p[i].place[j]!="")
				cout<<L.p[i].place[j]<<" ";
		cout<<endl; 
		cout<<"详情描述："<<L.p[i].detail<<endl;
	}
	return 0;
}


