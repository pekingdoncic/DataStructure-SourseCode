#include<bits/stdc++.h>
using namespace std;
struct Plant
{
	//植物信息定义 
	string name;										//植物名称 
	string sname;										//学名
	string place[100];									//分布地 
	int placenum;										//分布地个数 
	string detail;										//详情描述 
};


typedef struct LNode
{
    Plant data;    	   //结点的数据域   
    struct LNode *next; //指针域
}LNode,*LinkList;

void ReadFile(LinkList &L,string filename)
{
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
				temp.placenum=placenum;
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

bool Changep(LinkList &L,string name,string details,string filename)
{//修改植物信息
 //若该植物名称存在于plant.txt中，返回true，否则,返回false
	LinkList q=L->next;
	LinkList r=L->next;
	while(q)
	{
		if(q->data.name==name)
		{
			q->data.name=name;
			q->data.detail=details;
			//cout<<q->data.place[2].length()<<endl;
		ofstream of;
		of.open(filename.c_str());
		while(r)
		{
			int placenum=0;
			of<<r->data.name<<"#"<<r->data.sname<<"#";
			for(int i=0;r->data.place[i]!="";i++)
			{
				placenum++;
			}
			//if(name==r->data.name)
			//	cout<<"placenum: "<<placenum<<endl;
			for(int i=0;i<placenum;i++)
			{
				if(i==placenum-1)
				{
					of<<r->data.place[i];
					break;
				}
				else
				{
				of<<r->data.place[i]<<"@";
				}
			}
			of<<"#"<<r->data.detail<<endl;
			r=r->next;
		}
		of.close(); 
		return true;
		}
		else
		{
			q=q->next;
		}
	}
	return false;
}

void InitList(LinkList &L)
{//构造一个空的单链表L
    L=new LNode;
    L->next=NULL;
}

void check(string name,string filename)
{//读取文件，输出修改后植物信息 
	ifstream infile;
	infile.open(filename.c_str());    						//打开文件
	string line;
	while(getline(infile,line))
	{						//读取一行植物数据 
		Plant temp;										//暂存每一行植物数据 
		stringstream ss(line);							//分割每一行植物数据的4个数据项	
    	string s;										
    	int flag=0;
    	while (getline(ss,s,'#'))
		{
    		if(flag==0)	temp.name=s;
    		if(flag==1)	temp.sname=s;
    		if(flag==2)	
			{
    			stringstream ssplace(s);				//保存每一行植物数据的分布地 
    			string place;
    			int placenum=0;
    			while(getline(ssplace,place,'@'))
				{
    				temp.place[placenum]=place;
    				placenum++; 
				}
			}
    		if(flag==3)	temp.detail=s;
    		if(temp.name==name) 
			{
			   cout<<line<<endl;
			   break;
		    }
    		flag++;
		}
	} 
	infile.close();
}

int main()
{
	string name,details;
	cin>>name>>details;
	string filename="data_edit/plant.txt";
	LinkList L;
	InitList(L); 
	//读plant.txt文件
	ReadFile(L,filename); 
	if(Changep(L,name,details,filename)) 
	   check(name,filename);
	else
	   cout<<"修改失败"<<endl;
	return 0;
}

