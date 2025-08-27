#include<iostream>
#define MAXSIZE 100
using namespace std;
typedef struct BiTNode
{
	char data;
	struct BiTNode *lchild,*rchild;
}BiTNode,*BiTree;
void CreateBiTree(BiTree &T,char S[],int &i)
{//先序建立二叉树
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
void LongestPath(BiTree T,BiTree l[],int &longest)
{//二叉树最长路径的求解
    BiTree p=T,s[MAXSIZE];
    int top=0,tag[MAXSIZE];
    longest=0;
    while(p||top>0)
    {
//    	cout<<"1"<<endl;
    	while(p)
    	{
    		s[++top]=p;
    		tag[top]=0;
    		p=p->lchild;//这里把赋值号打成减号了！ 
		}
	if(tag[top]==1)
	{
		if(!s[top]->lchild&&!s[top]->rchild)
		{
			if(top>longest)
			{
				for(int i=1;i<=top;i++)
				{
					l[i]=s[i];
				}
				longest=top;
			}
		}
		top--;
	}
		else if(top>0)
		{
			tag[top]=1;
			p=s[top]->rchild;
		}
	}
}

int main()
{
	char S[100];
	while(cin>>S&&S[0]!='0')
	{
		int i=-1;
		BiTree T;
        BiTree l[MAXSIZE];
        int longest=0;
		CreateBiTree(T,S,++i);
		LongestPath(T,l,longest);
        cout<<longest<<endl;
       for(int k=1;k<=longest;k++)
          cout<<l[k]->data;
       cout<<endl;
	}
	return 0;
}
/*
abcd00e00f00ig00h00
abd00e00cf00g00
0
*/
//#include<iostream>
//using namespace std;
//int len;
//int ans[100];
//char path[100];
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
//void DFS(BiTree T,int n)
//{
//	if(T)
//	{
//		ans[n]=T->data;
//		if(!T->lchild&&!T->rchild)
//		{
//			if(n+1>len)
//			{
//				len=n+1;
//				for(int i=0;i<=n;i++)
//					path[i]=ans[i];
//			}
//		}
//		else
//		{
//			DFS(T->lchild,n+1);
//			DFS(T->rchild,n+1);
//		}
//	}
//}
//int main()
//{	
//	char S[100];
//	while(cin>>S&&S[0]!='0')
//	{
//		int i=-1;
//		BiTree T;
//		CreateBiTree(T,S,++i);
//		len=0;
//		DFS(T,len);
//		cout<<len<<endl;
//		for(i=0;i<len;i++)
//			cout<<path[i];
//		cout<<endl;
//	}
//	return 0;
//}



