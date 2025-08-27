#include<bits/stdc++.h>
using namespace std;
typedef struct TNode{
	string data;
	struct TNode *left;
	struct TNode *right;
	struct TNode *parent;
}TNode,*BiTree;

void InitTree(BiTree &BT)
{///初始化二叉树，根结点数据为"植物界"
	BT=new TNode;
	BT->left=NULL;
	BT->right=NULL;
	BT->data="植物界";
}
//BiTree BT;
//BiTree B=BT;
BiTree FindNodeByName(BiTree BT,string name)//这块递归的时候一定要先判断左右子树时候存在！
//同时，这种有返回值的函数最好要用一个变量接着！ 
{//根据植物名递归找到对应TNode结点，若不存在则返回NULL
//	if(BT)
//	{
////		cout<<"serach: "<<BT->data<<endl;
//		if(BT->data==name)
//			return BT;
//		else if(BT->left)
//		{
//			FindNodeByName(BT->left,name);
//		}
//		else if(BT->right)
//		{
//			FindNodeByName(BT->right,name);
//		}
//	}
//	return NULL;
//	if(name==BT->data)
//		return BT;
	BiTree t;
	if(BT->left)
	{
		t=FindNodeByName(BT->left,name);
		if(t)
			return t;
	}
	if(BT->right)
	{
		t=FindNodeByName(BT->right,name);
		if(t)
			return t;
	}
	return NULL;

//	if(BT)
//	{
//		if(BT->data==name)
//			return BT;
//		else
//		{
//		FindNodeByName(BT->left,name);
//		FindNodeByName(BT->right,name);	
//		}	
//	} 
//	return NULL;
}
//int depth;
//BiTree bianli(BiTree BT,string name)
//{
//	if(BT)
//	{
//		if(name==BT->data)
//			return BT;
//		else
//		{
//			bianli(BT->left,name);
//			bianli(BT->right,name);
//		}
//	}
//}
void CreateByFile(BiTree &BT,string filename)
{//根据文件名向树BT中添加结点
	ifstream is;
	is.open(filename.c_str());
	string line;
	string s;
	int flag=0;
	int j=0;
	while(getline(is,line))
	{
		stringstream ss(line);
		string s;
		string father;
		string child;
		flag=0;
		j++;
		while(getline(ss,s,'#'))
		{
			//cout<<"1"<<endl;
			if(flag==0) 
			{
				child=s;
				//cout<<s<<endl;
			}
			if(flag==1) 
			{
				father=s;
				//cout<<"father: "<<father<<endl;
			}
			flag++;
		}
		BiTree b=FindNodeByName(BT,father);//先找到父节点 
		//cout<<"2"<<endl;
		//cout<<b->data<<endl; 
		//b=b->left;//找到父节点的孩子那列 
	//	cout<<"BT->data"<<BT->right->data<<endl;
		BiTree T=new TNode;
			T->left=NULL;
			T->right=NULL;
			T->data=child;
			T->parent=b;
			//cout<<"T->data: "<<T->data<<endl;
		//cout<<"1"<<endl;
//		if(!b)
//			cout<<"wrong"<<endl;
//		else
//		//	cout<<"b->data: "<<b->data<<endl;
		if(b->left==NULL)
		{
			b->left=T;
			//cout<<"2"<<endl;
		}
		
		else
		{
			//cout<<"3"<<endl;
			b=b->left; //到达b节点的左孩子 
			while(b->right)
			{
				b=b->right;
			}
			b->right=T;
			
		}
		//找到b无右节点的时候再停止！ 
			
			//cout<<"1"<<endl;
			 
	}
//	BT=BT->left;
	is.close();
}
void show(BiTree T)
{
	if(T)
	{
		cout<<T->data<<endl;
		show(T->left);
		show(T->right);
	}
}

//int flag=0;
int i=0;
void FindClass(BiTree &BT,string name)
{//根据植物名，输出其从界到属的类别信息，需要自行定义递归函数（若还需用到栈，请自行定义）
//	cout<<name<<endl;
//	if(BT->left)
//	{
//		BT=BT->left;
//		while(BT->right)
//		{
//			FindClass(BT,name);
//			BT=BT->right;
//		}
//			
//	}
//	cout<<BT->data<<" "; 
	
	if(BT->right)
		FindClass(BT->right,name);
	if(BT->left)
	{	
		FindClass(BT->left,name);
		BiTree b=FindNodeByName(BT->left,name);
		if(b)
		{
			if(BT->data=="植物界")
			{
				cout<<BT->data<<endl;
//				i++;
//				cout<<i<<endl;
			}
			else
				cout<<BT->data<<" ";
		}		
	}
 
//	BiTree t=FindNodeByName(BT,name);
//	while(t->parent)
//	{
//		t=t->parent;
//		if(t->data=="植物界")
//			cout<<t->data<<endl;
//		else
//			cout<<t->data<<" ";
//	}
}


void CreateTree(BiTree &BT){
	//文件路径需要改为自己本地路径
	CreateByFile(BT,"relation6.txt");
	CreateByFile(BT,"relation5.txt");
	CreateByFile(BT,"relation4.txt");
	CreateByFile(BT,"relation3.txt");
	CreateByFile(BT,"relation2.txt");
	CreateByFile(BT,"relation1.txt");
}

int main()
{
	BiTree BT;
	InitTree(BT);
	CreateTree(BT);
//	show(BT);
	
//	string a="被子植物门";
//	string b="蕨类植物门";
//	string c="裸子植物门";
//	string d="植物界";
//	string name;
//	cin>>name;
	//BiTree bt=FindNodeByName(BT,c);
//	cout<<"1"<<endl;
//	if(bt==NULL)
//		cout<<"wrong"<<endl;
//	else
//		cout<<bt->data<<endl;
	while(1)
	{
		string name;
		cin>>name;
		if(name=="0")
			break;
		FindClass(BT,name);
	}
	return 0;
}
