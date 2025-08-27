#include <iostream>
#include <math.h>
using namespace std;
typedef struct LNode
{
    int data;
    struct LNode* next;
}LNode, * LinkList;
void CreateList_R(LinkList& L, int n)
{//后插法创建单链表
	L=new LNode;
   L->next=NULL;
   LinkList q=L;
   while(n--)
   {
       LinkList p=new LNode;
       cin>>p->data;
       p->next=NULL;
       q->next=p;
       q=p;
   }
}
//void DeleteEqualNode(LinkList& L, int n)
//{//删除链表中绝对值相等的结点
//	int flag[100];//用空间换时间 
//	for(int i=0;i<100;i++)
//		flag[i]=0;//key一定要赋值为空
//	LinkList p,pre;
//	p=L->next;
//	pre=p->next;
//	flag[abs(p->data)]=1;
//	while(pre)
//	{
//		if(flag[abs(pre->data)]==0)
//			flag[abs(pre->data)]=1;
//		else if(pre->next && flag[abs(pre->data)]==1)
//		{
//			p->next=pre->next;//替换掉重复数值的结点！ 
//		} 
//		else if(pre->next==NULL && flag[abs(pre->data)]==1)
//		{
//			p->next=NULL;
//		}
//		pre=pre->next;
//		if(p->next!=pre)
//			p=p->next;
//	 } 
//}
void DeleteEqualNode(LinkList& L, int n)
{
	int flag[100];
	for(int i=0;i<=100;i++){
		//TODO
		flag[i]=0;
	} 
	LinkList p,q;
	q=L->next;
	flag[abs(q->data)]=1;
	p=q->next;
	while(p){
		//TODO
		if(flag[abs(p->data)]==0){
			//TODO
			flag[abs(p->data)]=1;
			q->next=p;
			q=p;
		}
		else 
		{
			//TODO
			q->next=p->next;
		//	q=q->next;//这块语句有问题，因为有可能是指向野指针，所以不能q=q->next，这会无限循环的！
			//这块不能q=q-next,你想。如果后面有3个数值相同的元素，那么中间就包含了2个相同的元素！ 
			cout<<"2"<<endl;
		}
		p=p->next;
//		if(q->next!=NULL)
//		{
//				q=q->next;
//				cout<<"3"<<endl;
//		}
//		
//		if(q->next!=p)//这里一定注意让指针动！ 
//			q=q->next;
	} 
}

 
//  LinkList p=L;
//    int flag=1;
//    int a[100];
//    while(p->next)
//    {	
//    	if(abs(p->next->data)==n)
//    	{
//			if(flag==0)
//    		{
//	    		LinkList q=p->next;
//	    		p->next=q->next;
//	    		delete q;
//    		}
//    		else
//    		{
//    			flag=0;
//			}
//		}
//		p=p->next;
//	}
//}
//int f[1000];
//	for(int i=0;i<L->data+1;i++)
//		f[i]=0;	
//  	LinkList p=L,q;
//	while(p->next)
//	{
//		if(f[abs(p->next->data)])
//		{
//			q=p->next;
//			p->next=q->next;
//			delete(q);
//		}
//		else
//		{
//			f[abs(p->next->data)]=1;
//			p=p->next;
//		}
//	}
  
//int f[1000];
//	for(int i=0;i<L->data+1;i++)
//		f[i]=0;	
//  	LinkList p=L,q;
//	while(p->next)
//	{
//		if(f[abs(p->next->data)])
//		{
//			q=p->next;
//			p->next=q->next;
//			delete(q);
//		}
//		else
//		{
//			f[abs(p->next->data)]=1;
//			p=p->next;
//		}
//	}
//	int t[n+1];
//	for(int i=0;i<n;i++)
//	{
//		*(t+i)=0;
//	}
////	LinkList head=L;
//	LinkList p=L->next;
//	LinkList r=L;
//	while(p)
//	{
//		if(t[abs(p->data)]==1)
//		{
//			r->next=p->next;
//			delete p;
//			r=p->next;
//		}
//		else
//		{
//			t[abs(p->data)]=1;
//			r=p;
//			p=p->next;
//		}
//	}
//}
void PrintList(LinkList &L)
{//打印依次输出链表中的数据
    L=L->next;
    while(L){
        if(L->next!=NULL) cout<<L->data<<" ";
        else cout<<L->data;
        L=L->next;
    }
    cout<<endl;
}
int main()
{
    int n;
    while(cin>>n)
    {
        if(n==0) break;
        LinkList L;
        CreateList_R(L,n);
        DeleteEqualNode(L,n);
        PrintList(L);
    }
    return 0;
}

/*#include<iostream>
#include<math.h>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -2            
typedef struct LNode
{
    int data;
    struct LNode *next;
}LNode,*LinkList; 
int Abs(int x)
{ 
	return x>0?x:-x;
}
int InitList_L(LinkList &L,int n)			
{
	L=new LNode;
	L->data=-1;
	L->next=NULL;
	LinkList p,r=L;
	while(n--)
	{
		p=new LNode;
		cin>>p->data;
		if(Abs(p->data)>L->data)
			L->data=Abs(p->data);
		p->next=r->next;
		r->next=p;
		r=p;
	}
	return OK;
}
int Delete_L(LinkList &L)
{
	int f[1000];
	for(int i=0;i<L->data+1;i++)
		f[i]=0;	
  	LinkList p=L,q;
	while(p->next)
	{
		if(f[abs(p->next->data)])
		{
			q=p->next;
			p->next=q->next;
			delete(q);
		}
		else
		{
			f[abs(p->next->data)]=1;
			p=p->next;
		}
	}
  	p=L->next;
	while(p->next)
	{
		cout<<p->data<<" ";
		p=p->next;
	}
	cout<<p->data<<endl;
	return OK;
}
int main()
{
	LinkList L,p;
	int n;
	while(cin>>n&&n!=0)
	{
		InitList_L(L,n);
		Delete_L(L);
	}
	return 0;
}*/
