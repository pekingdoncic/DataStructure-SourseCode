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
void Decompose(LinkList& LA, LinkList& LB, LinkList& LC)
{//链表的分解    LA->LB、LC
	LB=new LNode;//也要初始化，不然没有空间，链表没地方存！ 
	LC=new LNode;
	LinkList a=LA->next;
	LinkList b=LB;//注意，这里不能=LB->next!因为这里LB，LC是刚刚建立的东西，没有next！ 
	LinkList c=LC;
	while(a)
	{
		if (a->data<0)
		{
			b->next=a;
			b=b->next;
		}
		else
		{
			c->next = a;
			c = c->next;
		}
		a=a->next;
	}	
	b->next = NULL;
	c->next = NULL;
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
    int n;
    while(cin>>n)
    {
        if(n==0) break;
        LinkList LA,LB,LC;
        CreateList_R(LA,n);
        Decompose(LA,LB,LC);
        PrintList(LB);
        PrintList(LC);
    }
    return 0;
}

