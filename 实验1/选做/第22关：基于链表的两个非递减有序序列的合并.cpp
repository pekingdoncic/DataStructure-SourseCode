#include <iostream>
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
void MergeList(LinkList& LA, LinkList& LB, LinkList& LC)
{//求基于链表的两个非递减有序序列的合并   结果存LC
   LinkList a=LA->next;
   LinkList b=LB->next;
   LinkList c=LC;
   LC=new LNode;
//   LC=c=LA;
   LC->next=NULL;//注意这里，因为写成俩个等号了！所以没有赋值！裂开！ 
   LinkList p=new LNode;
//   int num=0;//这块没有初始化为0，出来的是一个乱码！ 
  // int n=1; 
   while(a||b)  
   {
       if(!a)
       {
           p=b;
           b=b->next;
       }
       else if(!b)
       {
           p=a;
           a=a->next;
       }
       else if(a->data<=b->data)
       {
           p=a;
           a=a->next;
       }
       else
       {
           p=b;
           b=b->next;
       }
//       num++;
       p->next=c->next;
       c->next=p;
   }
//   cout<<num<<endl;
   delete b;
//   LinkList s=LA->next,t=NULL;	
//		while(s)
//		{ 
//			t=s;                 
//			s=s->next;          
//			t->next=a;             
//			a=t;                    
//		}
//		LA->next=NULL; 
}
void show(LinkList L1)
{
	while(L1->next)
	{
		L1=L1->next;
		cout<<L1->data<<" ";	
	}
	//cout<<L1->data<<endl;
}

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
    int n,m;
    while(cin>>n>>m)
    {
        if(n==0&&m==0) break;
        LinkList LA,LB,LC;
        CreateList_R(LA,n);
        CreateList_R(LB,m);
        MergeList(LA,LB,LC);
        PrintList(LC);
    }
    return 0;
}

 /*#include<iostream>
#include<string>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -2
typedef struct LNode
{
	int data;
	struct LNode *next;
}LNode,*LinkList;
int InitList_L(LinkList &L)			
{
    L=new LNode;			
    L->next=NULL;
	return OK;
}
int MergeList_L(LinkList &L1,LinkList &L2)
{
	LinkList H=L1,H1=L1,H2=L2;
	int i,n,m;
	while(cin>>n>>m&&n!=0&&m!=0)	
	{
		for(i=0;i<n;i++)
		{
			LinkList p=new LNode;		
			cin>>p->data;
			p->next=NULL;
			L1->next=p;
			L1=p;		
		}
		L1=H1;
		for(i=0;i<m;i++)
		{
			LinkList p=new LNode;		
			cin>>p->data;
			p->next=NULL;
			L2->next=p;
			L2=p;		
		}
		L2=H2;
 		LinkList p1=L1->next,p2=L2->next,p3=L1;
		while(p1&&p2)
		{
			if(p1->data<p2->data)
			{
				p3->next=p1;
				p3=p3->next;
				p1=p1->next;
			}
			else
			{	
				p3->next=p2;
				p3=p3->next;
				p2=p2->next;
			}
		}
		p3->next=p1?p1:p2;
		LinkList s=L1->next,t=NULL;	
		while(s)
		{ 
			t=s;                 
			s=s->next;          
			t->next=H1;             
			H1=t;                    
		}
		L1->next=NULL;                      
		L1=H1;	
		while(L1->next->next)
		{
			cout<<L1->data<<" ";	
			L1=L1->next;
		}
		cout<<L1->data<<endl;
		L1=H1;
	}
	return OK;
}
int main()
{
	LinkList L1,L2;
    InitList_L(L1);
   	InitList_L(L2);
    MergeList_L(L1,L2);
    return 0;                
}*/
