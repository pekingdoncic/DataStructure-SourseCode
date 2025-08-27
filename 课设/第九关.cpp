#include<bits/stdc++.h>
#define m 6600											//散列表的表长 
using namespace std;
struct Plant
{											//植物信息定义 
	string name;										//名称 
	string sname;										//学名
	string place[100];									//分布地 
	string detail;										//详情描述
};
typedef struct LNode
{          							//单链表 
	Plant data;
	struct LNode *next;
}LNode,*LinkList;
LinkList H[m];                                         	//链地址法散列表的存储表示，m个单链表 											
void InitList()
{   							
	//链表初始化 
	for(int i=0;i<m;i++)
	{
		H[i]=new LNode;
		H[i]->next=NULL;
	}
}
int Hash(string sname)
{
	//实现散列函数：字符串sname中各字符的下标（从0开始）的平方乘以字符对应的ASCII码值，相加后与6599取余 
	int sum=0;
    for(int i=0;i<sname.length();i++)
	{
		sum+=i*(int(sname[i])*int(sname[i]));
	}
	return sum%6599;
}
void ListInsert(Plant p,int &sumCmp)
{
	//往散列表中插入新的植物p
    //在插入的过程中统计总的比较次数sumCmp
	int pos=Hash(p.sname);
	LinkList r=H[pos];
	while(r->next)
	{
		r=r->next;
		sumCmp++;
	}
		LinkList q=new LNode;
		q->next=NULL;
		q->data=p;
		r->next=q;
		sumCmp++;
//	int h=Hash(p.sname);
//	LinkList q;
//	q=new LNode;
//	q->data=p;
//	LinkList r=H[h];
//	LinkList s=H[h]->next;
//	while(s)
//	{
//		sumCmp++;
//		r=s;
//		s=s->next;
//	}
//	q->next=s;
//	r->next=q;
//	sumCmp++;
//	int H0=Hash(p.sname);
//	LinkList q=H[H0];
//	sumCmp++;
//	while(q->next)
//	//工作指舒q指向链表的头结点
//	//移至表尾
//	{
//		q=q->next;
//		sumCmp++;
//	}
//	LNode *s=new LNode;
//	s->data=p;
//	s->next=NULL;
//	//生成新结点*s
//	//将新结点*s的数据城置为p
//	//特新结点*s插入在尾结点*q
//	q->next=s;
//	int h=Hash(p.sname );
//	LinkList q; 
//	q=new LNode;
//	q->data=p;
//	LinkList r=H[h];
//	LinkList s=H[h]->next;
//	while(s)
//	{
//	sumCmp++;r=s;
//	s=s->next;
//	}
//	q->next=s;
//	r->next=q;
//	sumCmp++;
} 
int ReadFile(int &sumCmp,string filename)
{
	//读取plant.txt文件，调用ListInsert函数将每条植物数据插入顺序表
	//返回树木数据的条数  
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
		ListInsert(temp,sumCmp);
	}
	is.close();
	//cout<<"j: "<<j<<endl;
	return j;
//	ifstream f;
//	f.open(filename.c_str());
//	string name;InitList();
//	int n=0;
//	while(getline(f,name,'#'))
//	{
//	Plant p;
//	p.name=name;
//	string data;
//	getline(f,data,'#');
//	p.sname=data;
//	int i=0;
//	getline(f,data,'#');
//	string place;
//	istringstream is(data);
//	while(getline(is,place,'@'))
//		p.place[i++]=place;
//	getline(f,p.detail);
//	ListInsert(p,sumCmp);
//	n++;
//	}
//	return n;
}
int SearchHL(string key)
{
	//在散列表HT中查找植物学名等于key的元素
	//若找到，则返回散列表的单元标号，否则返回-1 
	int num=Hash(key);
	//cout<<key<<endl;
//	cout<<"num: "<<num<<endl;
	//int j=0;
	LinkList p=H[num]->next;
	while(p)
	{
		if(key==p->data.sname)
		{
			return num;
		}
		//cout<<H[num]->data.sname<<endl; 
		p=p->next;
		//j++;
	}
	return -1;
}
double ASL_HL(int sumCmp,int count)
{
	//返回基于链地址法的散列查找的ASL 
	return (double)sumCmp/count;
} 

int main()
{
	InitList();
	string filename="plant.txt";
	int count=0; 										//记录植物数据的条数
	int sumCmp=0;										//在插入的过程中统计比较次数，便于计算ASL 
	count=ReadFile(sumCmp,filename.c_str());
	string sname;										//输入要查找的植物学名 
	getline(cin,sname);
	int flag=SearchHL(sname);
//	cout<<"flag: "<<flag<<endl;
	if(flag!=-1)
	{
		LinkList p=H[flag]->next;						//查找成功，将p指向单链表头结点
//		cout<<p->data.sname<<endl;
		while(p) 
		{
			if(p->data.sname==sname)
			{					//输出其他信息 
				cout<<"查找成功！"<<endl;
				cout<<"名称："<<p->data.name<<endl;
				cout<<"分布地：" ;
				for(int j=0;j<100;j++)
					if(p->data.place[j]!="")
						cout<<p->data.place[j]<<" ";
				cout<<endl; 
				cout<<"详情描述："<<p->data.detail<<endl;
				cout<<"平均查找长度ASL为："<<fixed<<setprecision(2)<<ASL_HL(sumCmp,count)<<endl;
				break;
			}
			p=p->next; 
		}

	}else{
		cout<<"查找失败！"<<endl;
	}
	return 0;
}


//int main()
//{
//	InitList();
//	string filename="plant.txt";
//	int count=0; 										//记录植物数据的条数
//	int sumCmp=0;										//在插入的过程中统计比较次数，便于计算ASL 
//	count=ReadFile(sumCmp,filename);
//	//cout<<count<<endl;
//	string sname;										//输入要查找的植物学名 
//	getline(cin,sname);
//	int flag=SearchHL(sname);
//	cout<<"flag: "<<flag<<endl;
//		cout<<"H[3530]: "<<H[3530]->data.sname<<endl;
//	//cout<<H[flag]->data.sname<<endl;
//	if(flag!=-1)
//	{
//		LinkList p=H[flag]->next;						//查找成功，将p指向单链表头结点
//		cout<<p->data.sname<<endl;
//		while(p) 
//		{
//			if(p->data.sname==sname)
//			{                //输出其他信息 
//				cout<<"查找成功！"<<endl;
//				cout<<"名称："<<p->data.name<<endl;
//				cout<<"分布地：" ;
//				for(int j=0;j<100;j++)
//					if(p->data.place[j]!="")
//						cout<<p->data.place[j]<<" ";
//				cout<<endl; 
//				cout<<"详情描述："<<p->data.detail<<endl;
//				cout<<"平均查找长度ASL为："<<fixed<<setprecision(2)<<ASL_HL(sumCmp,count)<<endl;
//				break;
//			}
//			p=p->next; 
//		}
//
//	}
//	else{
//		cout<<"查找失败！"<<endl;
//	}
//	return 0;
//}

