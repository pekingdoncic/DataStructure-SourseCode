 #include<iostream>
 #include <string.h>
using namespace std;
typedef struct BiTNode
{
	char data;
	struct BiTNode *lchild,*rchild;
}BiTNode,*BiTree;
void CreateBiTree(BiTree &T,char S[],int &i)
{////先序建立二叉树
    if(S[i]=='0')
		T=NULL;
	else
	{
		T=new BiTNode;
		T->data=S[i];
		CreateBiTree(T->lchild,S,++i);
		CreateBiTree(T->rchild,S,++i);
	}
}
int Compare(BiTree T1,BiTree T2)
{//判断两棵二叉树是否相等，不相等返回0，相等返回1	
/*这部分代码的实现有一个bug，就是子树不相等的时候，母树返回的仍然是1，这里我就真的不李姐了
这个bug我也不太会去修正！ 
原来代码的实现是依靠一个全局变量，就是每次输入一个二叉树，flag为1，而当任何一个地方不一样就修改为0！
用递归这种算法我是不太会怎么设置变量让这个返回值变成0！ 
	if((T1&&!T2)||(!T1&&T2))
	{
		return 0;
	}	
	if(T1&&T2)
	{
    	if(T1->data!=T2->data)
    	{
    		cout<<"2"<<endl;
			return 0;
		}
//		cout<<"lchild: "<<Compare(T1->lchild,T2->lchild)<<endl;
//		cout<<"rchild: "<<Compare(T1->rchild,T2->rchild)<<endl;
		Compare(T1->lchild,T2->lchild);
		Compare(T1->rchild,T2->rchild);
	}
	else
		return 1;
		*/ 
	 if(T1==NULL && T2==NULL)    
	        return 1;//空树则相等
	        
	    else if(T1==NULL || T2==NULL)
	        return 0;//一个空一个不空则不等
	    
	    if(T1->data != T2->data)
	        return 0;//结点数据不同不等
	        
	    int left=0,right=0;
	    left=Compare(T1->lchild,T2->lchild);//判断左子树
	    right=Compare(T1->rchild,T2->rchild);
	    return (left&&right); //左右子树都相等返回1  
	}
int main()
{
	char S1[100],S2[100];
	while(cin>>S1&&S1[0]!='0')
	{
		cin>>S2;
		int i=-1,j=-1;
	  	BiTree T1,T2;
		CreateBiTree(T1,S1,++i);
		CreateBiTree(T2,S2,++j);
		//cout<<"main: "<<Compare(T1,T2)<<endl;
		if(!Compare(T1,T2))
			cout<<"NO"<<endl;
		else
			cout<<"YES"<<endl;
	}
	return 0;
}
/*
abcd00e00f00ig00h00
abcd00e00f00ig00h00
abd00e00cf00g00
abd00e00cf00h00
ab00c00
ab00c00
abcd00000
abce00000
ab00ca0b000
ab00ca0b000
0
YES
NO
YES
NO
YES
*/

//#include<iostream>
//using namespace std;
//int flag;
//typedef struct BiTNode
//{
//	char data;
//	struct BiTNode *lchild,*rchild;
//}BiTNode,*BiTree;
//void CreateBiTree(BiTree &T,char S[],int &i)
//{
//	if(S[i]=='0')
//		T=NULL;
//	else
//	{
//		T=new BiTNode;
//		T->data=S[i];
//		CreateBiTree(T->lchild,S,++i);
//		CreateBiTree(T->rchild,S,++i);
//	}
//}
//void Compare(BiTree T1,BiTree T2)
//{
//	if((T1&&!T2)||(!T1&&T2))
//		flag=0;
//	if(T1&&T2)
//	{
//    	if(T1->data!=T2->data)
//			flag=0;
//		Compare(T1->lchild,T2->lchild);
//		Compare(T1->rchild,T2->rchild);
//	}
//	cout<<flag<<endl;
//}
//int main()
//{
//	char S1[100],S2[100];
//	while(cin>>S1&&S1[0]!='0')
//	{
//		cin>>S2;
//		int i=-1,j=-1;
//	  	BiTree T1,T2;
//		CreateBiTree(T1,S1,++i);
//		CreateBiTree(T2,S2,++j);
//		flag=1;
//		Compare(T1,T2);
//		cout<<"flag:"<<flag<<endl;
//		if(flag==0)
//			cout<<"NO"<<endl;
//		else
//			cout<<"YES"<<endl;
//	}
//	return 0;
//}

 
