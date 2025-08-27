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
void show(LinkList L)
{	L=L->next;
	while(L)
	{
		cout<<L->data.name<<endl;
		cout<<L->data.sname<<endl;
		int i=0;
		while(i<L->data.place[i].length()!=0)
		{
//		cout<<L->data.place[i].length()<<endl;
		cout<<L->data.place[i]<<endl;
		i++;
		}
		cout<<L->data.detail<<endl;
		L=L->next;
	}
}
void Deletep(LinkList &L,string name,string filename)
{//删除指定植物信息
	//ReadFile(L,filename);
	LinkList r=L;
	while(r->next)
	{
		if(r->next->data.name==name)
		{
			LinkList q=r->next;
			r->next=q->next;
			delete q;
			break; 
		}
		r=r->next;	
	} 
	r=L->next;
	ofstream of;
	of.open(filename.c_str());
	while(r)
	{
		of<<r->data.name<<"#"<<r->data.sname<<"#";
		for(int i=0;i<r->data.place[i].length();i++)
		{
			if(i==r->data.place[i].length()-1)
			{
				of<<r->data.place[i];
				//cout<<sizeof(r->data.place)<<endl;
				break;
			}
			of<<r->data.place[i]<<"@";
		}
		of<<"#"<<r->data.detail<<endl;
		r=r->next;
	}
		of.close(); 
}


void InitList(LinkList &L)
{//构造一个空的单链表L
    L=new LNode;
    L->next=NULL;
}

int check(string name,string filename)
{//读取文件，判断是否删除成功 
	ifstream infile;
	infile.open(filename.c_str());    					
	string line;
	while(getline(infile,line))
	{						                            //读取一行植物数据 
		Plant temp;										//暂存每一行植物数据 
		stringstream ss(line);							//分割每一行植物数据的4个数据项	
    	string s;										
    	int flag=0;
    	while (getline(ss,s,'#'))
		{
    		if(flag==0)	temp.name=s;
    		if(temp.name==name) 
			{
				infile.close();
			    return 0;
		    }
    		flag++;
		}
	} 
	infile.close();
	return 1;
}

string PlantInfo(string name,string filename)
{//查找待删除植物信息
	ifstream infile;
	infile.open(filename.c_str());    						//打开文件
	string line;
	while(getline(infile,line))
	{						//读取一行植物数据 
		string temp;										//暂存每一行植物数据 
		stringstream ss(line);							//分割每一行植物数据的4个数据项	
    	string s;										
    	int flag=0;
    	while(getline(ss,s,'#'))
		{
    		if(flag==0)	temp=s;
    		flag++;
    		if(temp==name)
    		   return line;
            break;
		}
	}
     return "";
}

int main()
{
	string name;
	cin>>name;
	LinkList L;
	InitList(L);
	string filename="data_edit/plant.txt";
	//读plant.txt文件 
	ReadFile(L,filename); 
    string plant;
    if(PlantInfo(name,filename)!="")
    {
		plant=PlantInfo(name,filename);
		Deletep(L,name,filename);   
		if(check(name,filename))                  //如果删除成功，输出已删除植物的全部信息     
		   	cout<<plant<<endl;
		else
		   	cout<<"删除失败"<<endl;
    }
    else
       	cout<<"删除失败"<<endl;
	
	return 0;
}

