#include<bits/stdc++.h>
#define MAXSIZE 10000
using namespace std;
struct Plant
{											//植物信息定义 
	string name;										//名称 
	string sname;										//学名
	string place[100];									//分布地 
	string detail;										//详情描述 
};
typedef struct
{            								//顺序表
	Plant *plant;
	int length; 
}SqList;
void InitList(SqList &L)
{   							
	//顺序表初始化 
	L.plant=new Plant[MAXSIZE];     //动态分配存储空间        
    if(!L.plant)exit(OVERFLOW);    //分配空间失败，则程序结束                    
    L.length=0;         
}
void ListInsert(SqList &L,int i,Plant p)
{
	//在顺序表L中第i个位置插入新的植物p 
	for(int j=L.length-1;j>=i-1;j--)//注意结束条件！要非常小心！ 
	{
		L.plant[j+1]=L.plant[j];
	}
	L.plant[i-1]=p;
	L.length++;
}
void ReadFile(SqList &L,string filename)
{
	//读取plant.txt文件，调用ListInsert函数将每条植物数据插入顺序表 
	ifstream is;
	if(!is)
		exit(0);
	is.open(filename.c_str());
	string line;
	string s;
	int flag=0;
	int i=0;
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
			//	temp.placenum=placenum;
			}
			if(flag==3) temp.detail=s;
			flag++;
		}
		L.plant[i]=temp;
		i++;
	}
	L.length=i;
	is.close();
}
int Search_Seq(SqList L,string key){
	//在顺序表L中顺序查找植物学名等于key的数据元素
	//若找到，则返回该元素在表中的下标，否则返回-1
	for(int i=0;i<L.length;i++)
	{
		if(L.plant[i].sname==key)
			return i;
	}
	return -1;
}
double ASL_Seq(SqList L)
{
	//返回基于顺序表的顺序查找的ASL 
	//cout<<L.length+1<<endl;
	return ((double)L.length+1)/2;
} 

int main(){
	SqList L;
	InitList(L); 
	string filename="plant.txt";
	ReadFile(L,filename);
	string sname;										//输入要查找的植物学名 
	getline(cin,sname);
	int flag=Search_Seq(L,sname);
	if(flag!=-1){
		cout<<"查找成功！"<<endl;
		cout<<"名称："<<L.plant[flag].name<<endl;
		cout<<"分布地：" ;
		for(int j=0;j<100;j++)
			if(L.plant[flag].place[j]!="")
				cout<<L.plant[flag].place[j]<<" ";
		cout<<endl; 
		cout<<"详情描述："<<L.plant[flag].detail<<endl;
		cout<<"平均查找长度ASL为："<<fixed<<setprecision(2)<<ASL_Seq(L)<<endl;
	}else{
		cout<<"查找失败！"<<endl;
	}
	return 0;
}

