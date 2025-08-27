 #include<iostream>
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
int num=0;
void AllPath(BiTree T,char path[],int pathlen)
{//二叉树叶子结点到根结点的路径的求解
   if(T!=NULL)
   {
   	num++;
   	cout<<"num: "<<num<<endl;
   	if(T->lchild==NULL&&T->rchild==NULL)
   	{
   		cout<<T->data;
		for(int i=pathlen-1;i>=0;i--)
		{
			num++;
			cout<<path[i]<<" ";
			cout<<"num: "<<num<<endl;		
		}
		cout<<endl; 
	}
	else
	{
		path[pathlen]=T->data;
		pathlen++;
		AllPath(T->lchild,path,pathlen);
		AllPath(T->rchild,path,pathlen);
		pathlen--;
		num++;
		cout<<"num: "<<num<<endl;
	}
	}
	cout<<"num: "<<num<<endl;
}
char path[100];  //路径数组，存储路径上每个结点的值

int main()
{
	char S[100];
	while(cin>>S&&S[0]!='0')
	{
		int i=-1;
		BiTree T;
		CreateBiTree(T,S,++i);
		int pathlen=0;         //初始化路径到根结点的长度为0
        AllPath(T,path,pathlen);
	}
	return 0;
}

