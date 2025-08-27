#include<bits/stdc++.h>
#include<fstream>
using namespace std;
struct Plant
{
	//植物信息定义 
	string name;										//植物名称 
	string sname;										//学名
	string place[100];									//分布地 
	string detail;										//详情描述 
};

typedef struct LNode
{
    Plant data;    	   //结点的数据域   
    struct LNode *next; //指针域
}LNode,*LinkList;

void ReadFile(LinkList &L, string filename)
{//从文件中读取数据，存入链表L中
	ifstream is;
	if(!is)
		exit(0);
	is.open(filename.c_str());
	string line;
	string s;
	int flag=0;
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
			}
			if(flag==3) temp.detail=s;
			flag++;
		}
		LinkList q=new LNode;
		q->data=temp;
		q->next=NULL;
		r->next=q;
		r=q;
	}
	is.close();
}

int InPlant(LinkList L,string name)
{//判断该植物名称name是否存在于链表中
	LinkList r=L;
	while(r)
	{
		if(name==r->data.name)
		{
//			cout<<name<<endl;
//			cout<<r->data.name<<endl;
			return 1;
		}
		r=r->next;
	}
	return 0;
}

bool InsertPlant(LinkList &L, string filename)
{//增加植物信息，输入植物的名称、学名、分布地和详情描述信息，将该植物的基本信息添加到plant.txt中的最后
 //如果该植物名称存在于plant.txt中，返回false，否则，返回true
	Plant temp;
	getline(cin,temp.name);
	getline(cin,temp.sname);
	int placenum;
	cin>>placenum;
	for(int i=0;i<placenum;i++)
	{
		cin>>temp.place[i];
	}
	cin>>temp.detail;
	if(InPlant(L,temp.name)==1)
	{
		return false;
	}
	else
	{
//		LinkList r=L;
//		while(r->next)
//		{
//			r=r->next;
//		}
//		LinkList q=new LNode;
//		q->data=temp;
//		r->next=q;
//		r=q;
		ofstream of;
		of.open(filename.c_str(),ios::app);
		of<<endl;
		of<<temp.name<<'#'<<temp.sname<<'#';
		for(int i=0;i<placenum;i++)
		{
			if(i==placenum-1)
			{
				of<<temp.place[i];
				break;
			}
			of<<temp.place[i]<<"@";
		}
		of<<"#"<<temp.detail<<endl;
		of.close(); 
		return true;
	}

}

void InitList(LinkList &L)
{//构造一个空的单链表L
    L=new LNode;
    L->next=NULL;
}

void Check(string filename)
{//读取文件最后一行内容，即新增植物信息 
	ifstream infile;
	infile.open(filename.c_str());    						//打开文件
	string line, last_line;
	while (getline(infile, line))
	{
		last_line = line;
	}
	cout << last_line << endl;
	infile.close();
}

int main(){
	LinkList L;
	string filename="data_edit/plant.txt";
	InitList(L); 
	//读plant.txt文件 
	ReadFile(L,filename); 
	if(InsertPlant(L,filename))   
	   Check(filename); 
	else 
	   cout<<"增加失败\n";   
	return 0;
}


