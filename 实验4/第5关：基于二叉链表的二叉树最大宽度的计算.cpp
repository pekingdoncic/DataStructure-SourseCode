 #include <iostream>
#include <string.h>
using namespace std;

typedef struct BiTNode
{
    char data;
    struct BiTNode *lchild,*rchild;
}BiTNode,*BiTree;

BiTree CreateBiTree(int &pos, char *str)
{// 先序建立二叉树
	BiTree T;
	if(str[pos]=='0')
		return NULL;	
	else
	{
		T=new BiTNode;
		T->data=str[pos];
		T->lchild=CreateBiTree(++pos,str);
		T->rchild=CreateBiTree(++pos,str);
		 return T;
	}
}

int Width(BiTree T)
{// 求二叉树T最大宽度
   if(T==NULL)
		return 0;
 	BiTree Q[100];
  	int front=1,rear=1,last=1,width=0,WidthMax=0;
	Q[rear]=T;	
	while(front<=last)
	{
		//cout<<"width: "<<width<<endl; 
      	width++;
		BiTree P=Q[front++];
		if(P->lchild)		
			Q[++rear]=P->lchild;
		if(P->rchild)
			Q[++rear]=P->rchild;
		if(front>last)
		{
			cout<<"rear: "<<rear<<endl;
			cout<<"last: "<<last<<endl;
			cout<<"Q[rear]: "<<Q[rear]<<endl; 
			last=rear;//指向下一层最右端元素 
			WidthMax=WidthMax>width?WidthMax:width;
			width=0;
		}
	}
  	return WidthMax;
} 
int main()
{
    char str[1000];
    while(cin>>str)
    {
        if(strcmp(str,"0")==0) break;
        int pos=0;                         // 标记字符串处理位置
        BiTree root=CreateBiTree(pos,str);
        cout<<Width(root)<<endl;
    }
//	int i=0;
//	cout<<++i<<endl;
//	i=0;
//	cout<<i++<<endl;
    return 0;
}
/*
abcd00e00f00ig00h00
abd00e00cf00g00
0
4
4
*/


