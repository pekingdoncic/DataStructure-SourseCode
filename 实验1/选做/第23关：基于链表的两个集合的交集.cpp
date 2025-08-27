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

void Intersection(LinkList& LA, LinkList& LB)
{
	LinkList pa, pb, pc;
	pa = LA->next;
	pc = LA;
	while (pa)
	{
		int flag = 1;
		pb = LB->next;
		while (pb)
		{
			if (pb->data == pa->data)
			{
				flag = 0;
				break;
			}
			else
				pb = pb->next;
		}
		if (!flag)
		{
            pc->next = pa;
			pc = pa;
			pa = pa->next;
		}	
		else
			pa = pa->next;
	}
	pc->next=NULL;
	delete LB;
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
        LinkList LA,LB;
        CreateList_R(LA,n);
        CreateList_R(LB,m);
        Intersection(LA,LB);
        PrintList(LA);
    }
    return 0;
}
/*void Intersection(LinkList& LA, LinkList& LB)
{//求基于链表的两个集合的交集    结果存LA
    LinkList p,p1=LA->next,p2=LB->next,p3=LA;
	while(p1&&p2)
	{
		if(p2->data==p1->data)
		{
          	p3->next=p1;
			p3=p1;
			p1=p1->next;
			p2=p2->next;
		}
		else if(p1->data<p2->data)
			p1=p1->next;
		else
			p2=p2->next;
	}
	p3->next=NULL;
	while(p1)
		p1=p1->next;
	while(p2)
		p2=p2->next;
  	p=LA->next;
	while(p->next)
	{
		cout<<p->data<<" ";
		p=p->next;
	}
	cout<<p->data<<endl;
}*/
