#include<bits/stdc++.h>
using namespace std;
typedef struct TNode{
	string data;
	struct TNode *left;
	struct TNode *right;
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
		//找到b无右节点的时候再停止！ 
			
			//cout<<"1"<<endl;
			 
	}
//	BT=BT->left;
	is.close();
}
void visit(BiTree BT,string &out) 
{
	//BT=BT->left;
	while(BT)
	{
		if(BT->left==NULL&&BT->data.substr(BT->data.length()-3,3)!="界"&&BT->data.substr(BT->data.length()-3,3)!="门"&&BT->data.substr(BT->data.length()-3,3)!="纲"&&BT->data.substr(BT->data.length()-3,3)!="目"&&BT->data.substr(BT->data.length()-3,3)!="科"&&BT->data.substr(BT->data.length()-3,3)!="属")
			{
               // cout<<BT->data<<" ";
                out=out+BT->data+" ";
            }
            
		else
		{
			visit(BT->left,out);
		}
		BT=BT->right;
	}
}
void FindSubLeaf(BiTree &BT,string name)
{//根据分类词（门、纲、目、科、属中的一个），输出隶属于该分类词的植物，空格分隔
	BiTree t=FindNodeByName(BT,name);
	t=t->left;
    string out;
//	cout<<t->data<<endl;
	visit(t,out);
		cout<<out.substr(0,out.length()-1)<<endl;
}
	//cout<<t->data<<endl;
//	t=t->left;
//	while(t)
//	{
//		cout<<t->data<<" ";
////		if(t->right)
//			t=t->right;
//	}
//	cout<<endl;
	
//	BiTree q=t;
//	int num=0;
//	while(q->left)
//	{
//		q=q->left;
//		num++;
//	}
//	cout<<num<<endl;
//	for(int i=0;i<num;i++)
//	{
//		t=t->left;
		
//	}

//	while(t->right)
//	{
//		BiTree bt=t;
//		while(bt->left)
//		t=t->right;
//	}

void CreateTree(BiTree &BT){
	//文件路径需要改为自己本地路径
	CreateByFile(BT,"relation6.txt");
	CreateByFile(BT,"relation5.txt");
	CreateByFile(BT,"relation4.txt");
	CreateByFile(BT,"relation3.txt");
	CreateByFile(BT,"relation2.txt");
	CreateByFile(BT,"relation1.txt");
}

int main(){
	BiTree BT;
	InitTree(BT);
	CreateTree(BT);
	while(1){
		string name;
		cin>>name;
		if(name=="0")
			break;
		FindSubLeaf(BT,name);
	}
	return 0;
}

