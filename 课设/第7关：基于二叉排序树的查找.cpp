#include<bits/stdc++.h>
#include <iostream>
#include <string>
#include <fstream>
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
void InitBSTree(BSTree &T){   							
	//二叉排序树初始化 
	T = new BSTNode;
	T = NULL;
}
void BSTreeInsert(BSTree &T,Plant temp){
	if(T==NULL)
	{
		BSTree S = new BSTNode;
		S->data = temp;
		S->lchild=S->rchild=NULL;
		T=S;
	}
	else if(temp.sname<=T->data.sname)	BSTreeInsert(T->lchild,temp);
	else if(temp.sname>T->data.sname) 	BSTreeInsert(T->rchild,temp);
}
int ReadFile(BSTree &T,string filename){
	//读取plant.txt文件，调用BSTreeInsert函数将每条植物数据插入二叉排序树
	//返回树木数据的条数 
	ifstream infile;
	infile.open(filename.c_str());
	string line;
//	LinkList r=L;
//	LinkList p;
	int ii = 0;//树木数据条数 
	while(getline(infile,line))
	{
		Plant temp;
		stringstream ss(line);
		string s;
		int flag=0;
		while(getline(ss,s,'#'))
		{
			if(flag==0)	temp.name=s;
			if(flag==1)	temp.sname=s;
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
			if(flag==3)	temp.detail=s;
			flag++;
		}
		BSTreeInsert(T,temp);
		ii++; 
//		p=new LNode;
//		p->data=temp;
//		p->next=NULL;
//		r->next = p;
////		r=r->next;
//		r = p;
	}
	infile.close();	
	return ii;
}
void InOrderTraverse(BSTree T){
	//中序遍历二叉树T的递归算法
	if(T)
	{
		InOrderTraverse(T->lchild);
		InOrderTraverse(T->rchild);
	}
}
void COUNT_tree(BSTree T,double depth,double &number)
{//depth一定要外部输入1，number是计算asl用的层数×个数 
	if(T==NULL)
	{
		return;
	}	
	number += depth;
	COUNT_tree(T->lchild,depth+1,number);
	COUNT_tree(T->rchild,depth+1,number);
}
BSTree SearchBST(BSTree T,string key){
	//在根指针T所指二叉排序树中递归地查找某植物学名等于key的数据元素
 	//若查找成功，则返回指向该数据元素结点的指针，否则返回空指针
	if(T!=NULL&&key==T->data.sname)	return T;
	else if(T!=NULL&&key<T->data.sname)	return SearchBST(T->lchild,key);
	else if(T!=NULL&&key>=T->data.sname)	return SearchBST(T->rchild,key);
	else return NULL;
}

double ASL_BSTree(BSTree T,int count)
{	//返回基于二叉排序树查找的ASL
	double num=0;
   	COUNT_tree(T,1,num);
   	
	cout<<num<<endl;
	cout<<count<<endl; 
   	return (double)num/count;
} 

//main
int main(){
	BSTree T;
	InitBSTree(T); 
	int count=0;
	string filename="data_edit/plant.txt";
	count=ReadFile(T,filename);
//	InOrderTraverse(T);									//输出二叉排序树，测试是否创建成功 
	string sname;										//输入要查找的植物学名 
	getline(cin,sname);
	BSTNode *t=SearchBST(T,sname);
	if(t!=NULL){
		cout<<"查找成功！"<<endl;
		cout<<"名称："<<t->data.name<<endl;
		cout<<"分布地：" ;
		for(int j=0;j<100;j++)
			if(t->data.place[j]!="")
				cout<<t->data.place[j]<<" ";
		cout<<endl; 
		cout<<"详情描述："<<t->data.detail<<endl;
		//cout<<"count:"<<count;
		cout<<"平均查找长度ASL为："<<fixed<<setprecision(2)<<ASL_BSTree(T,count)<<endl;
	}else{
		cout<<"查找失败！"<<endl;
	}
	return 0;
}
