#include<bits/stdc++.h>
using namespace std;
struct Plant{											//植物信息定义 
	string name;										//名称 
	string sname;										//学名
	string place[100];									//分布地 
	string detail;										//详情描述 
};
typedef struct BSTNode{									//二叉排序树 
   Plant data;
   struct BSTNode *lchild,*rchild;
}BSTNode,*BSTree;
void InitBSTree(BSTree &T)
{   							
	//二叉排序树初始化 
	T=new BSTNode;
	T->lchild=NULL;
	T->rchild=NULL;
}
void BSTreeInsert(BSTree &T,Plant temp)
{
	if(T==NULL)
	{
		BSTree s=new BSTNode;
		s->data=temp;
		s->lchild=NULL;
		s->rchild=NULL;
		T=s;
	}
	else if(T->data.sname>temp.sname)
	{
		BSTreeInsert(T->lchild,temp);
	}
	else if(T->data.sname<temp.sname)
	{
		BSTreeInsert(T->rchild,temp);
	}
}
int ReadFile(BSTree &T,string filename)
{
	//读取plant.txt文件，调用BSTreeInsert函数将每条植物数据插入二叉排序树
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
		BSTreeInsert(T,temp);
	}
	is.close();
	return j;
}
void InOrderTraverse(BSTree T)
{
	//中序遍历二叉树T的递归算法
	InOrderTraverse(T->lchild);
	cout<<T->data.sname<<endl;
	InOrderTraverse(T->rchild);
}
BSTree SearchBST(BSTree T,string key)
{
	//在根指针T所指二叉排序树中递归地查找某植物学名等于key的数据元素
 	//若查找成功，则返回指向该数据元素结点的指针，否则返回空指针
	if(!T||key==T->data.sname)
		return T;
	else if(key<T->data.sname)
		return SearchBST(T->lchild,key);
	else return SearchBST(T->rchild,key);
		
}

//int num=0;
int cishu(BSTree T,int num)
{
    num++;
     int s=num;
    if(T->lchild)
    	num+=cishu(T->lchild,s);
    if(T->rchild)
    {
        num+=cishu(T->rchild,s);
    }
    return num;
}
double ASL_BSTree(BSTree T,int count)
{
	//返回基于二叉排序树查找的ASL
    // for(int i=0;i<z;i++)
    // {
    //     SearchBST(T,str[i]);
    // }
    // cout<<"count:"<<count<<endl;
    // cout<<"cishu"<<cishu(T,0)<<endl;
//    cout<<cishu(T,0)<<endl; 
//    cout<<count<<endl;
    return cishu(T,0)*1.0/count;
} 


int main()
{
	BSTree T;
	InitBSTree(T); 
	int count=0;
	string filename="plant.txt";
	count=ReadFile(T,filename);
//	InOrderTraverse(T);									//输出二叉排序树，测试是否创建成功 
	string sname;										//输入要查找的植物学名 
	getline(cin,sname);
	BSTNode *t=SearchBST(T,sname);
	if(t!=NULL)
	{
		cout<<"查找成功！"<<endl;
		cout<<"名称："<<t->data.name<<endl;
		cout<<"分布地：" ;
		for(int j=0;j<100;j++)
			if(t->data.place[j]!="")
				cout<<t->data.place[j]<<" ";
		cout<<endl; 
		cout<<"详情描述："<<t->data.detail<<endl;
		cout<<"平均查找长度ASL为："<<fixed<<setprecision(2)<<ASL_BSTree(T,count)<<endl;
	}
	else
	{
		cout<<"查找失败！"<<endl;
	}
	return 0;
}


