#include<bits/stdc++.h>
using namespace std;
typedef struct TNode{
	string data;
	struct TNode *left;
	struct TNode *right;
	//struct TNode *parent;
}TNode,*BiTree;


void InitTree(BiTree &BT)
{//初始化二叉树，根结点数据为"植物界"
	BT=new TNode;
	BT->left=NULL;
	BT->right=NULL;
	BT->data="植物界";
}

BiTree FindNodeByName(BiTree BT,string name)
{//根据数据递归找到相应结点，若不存在则返回NULL
	if(name==BT->data)
		return BT;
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
}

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
			//T->parent=b;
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
	}
	is.close();
}

void FindBrother(BiTree &BT,string name)
{//根据植物名，输出其兄弟信息，空格分隔
//	BiTree b=FindNodeByName(BT,name);
//	if(b)
//	{
//		b=b->parent;
//		b=b->left;//找到第一个孩子 
//		while(b)
//		{
//			if(b->data==name)
//			{
//				b=b->right;
//				continue;
//			}
//			else if(b->right==NULL)
//				cout<<b->data<<endl;
//			else
//			{
//				cout<<b->data<<" ";
//			}	
//			b=b->right;
//		}
//	}
	if(BT->right)
	{
		FindBrother(BT->right,name);
	}
	if(BT->left)
	{
		FindBrother(BT->left,name);
		BiTree t=FindNodeByName(BT->left,name);
		if(t)
		{
			if(BT->data.substr(BT->data.length()-2,2)=="属")
			{
				BT=BT->left;
				while(BT->right)
				{
					if(BT->data==name)
						BT=BT->right;
					if(BT->right==NULL)
					{
						cout<<BT->data<<endl;
					}
					else
					{
						cout<<BT->data<<" ";
							BT=BT->right;
					}	
				
				}
			}
		}
	}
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
	while(1){
		string name;
		cin>>name;
		if(name=="0")
			break;
		FindBrother(BT,name);
	}
	return 0;
}
