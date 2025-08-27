#include<bits/stdc++.h>
using namespace std;
struct Plant{											//植物信息定义 
	string name;										//名称 
	string sname;										//学名
	string place[100];									//分布地 
	string detail;										//详情描述 
};
typedef struct LNode{          							//单链表 
	Plant data;
	struct LNode *next;
}LNode,*LinkList; 
void InitList(LinkList &L)
{   							
	//链表初始化 
  L=new LNode;
    L->next=NULL;
}
void ListInsert(LinkList &L,int i,Plant temp)
{
	//在带头结点的单链表L中第i个位置插入新结点
	LinkList r=L;
	int j=0;
	while(r)
	{
		if(j==i-1)
		{
			LinkList q=new LNode;
			q->data=temp;
			q->next=r->next;
			r->next=q;
			r=q;
			break;
		}
		r=r->next;
		j++;
	}
}

int ReadFile(LinkList &L,string filename){
	//读取plant.txt文件，调用ListInsert函数将每条植物数据插入链表
	//返回树木数据的条数 
	ifstream is;
	if(!is)
		exit(0);
	is.open(filename.c_str());
	string line;
	string s;
	int flag=0;
	int j=0;
	LinkList r=L;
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
		ListInsert(L,j+1,temp);
		j++;
	}
	is.close();
	return j;
}
LNode *LocateElem(LinkList L,string key)
{
	//在带头结点的单链表L中查找植物学名为key的元素 
	LinkList r=L;
	while(r)
	{
		if(r->data.sname==key)
		{
			return r;
		}
		r=r->next;
	}	
}
double ASL_LinkList(LinkList L,int count)
{
	//返回基于链表的顺序查找的ASL 
	return ((double)count+1)/2;
} 

int main(){
	LinkList L;
	InitList(L);
	string filename="plant.txt"; 
	int count=0;
	count=ReadFile(L,filename);
	string sname;										//输入要查找的植物名称 
	getline(cin,sname);
	LNode *p=LocateElem(L,sname);
	if(p!=NULL){
		cout<<"查找成功！"<<endl;
		cout<<"名称："<<p->data.name<<endl;
		cout<<"分布地：" ;
		for(int j=0;j<100;j++)
			if(p->data.place[j]!="")
				cout<<p->data.place[j]<<" ";
		cout<<endl; 
		cout<<"详情描述："<<p->data.detail<<endl;
		cout<<"平均查找长度ASL为："<<fixed<<setprecision(2)<<ASL_LinkList(L,count)<<endl;
	}else{
		cout<<"查找失败！"<<endl;
	}
	return 0;
}

