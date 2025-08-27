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
void Difference(LinkList& LA, LinkList& LB)
{//求基于链表的两个集合的差集
    LinkList a, b, c;
	a = LA->next;
	c = LA;
	while (a)
	{
		int flag = 1;
		b = LB->next;
		while (b)
		{
			if (b->data == a->data)
			{
				flag = 0;
				break;
			}
			else
				b = b->next;
		}
		if (flag)
		{
			c->next=a;
			c=a;
			a=a->next;
		}
		else
			a=a->next;
	}
	c->next=NULL;
	delete LB;
}
void PrintList(LinkList &L)
{//依次输出链表中的数据和该集合的元素个数
    L=L->next;
    int s=0;
    while(L)
    {
        if(L->next!=NULL) cout<<L->data<<" ";
        else cout<<L->data;
        L=L->next;
        s++;
    }
    cout<<endl<<s<<endl;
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
        Difference(LA,LB);
        PrintList(LA);
    }
    return 0;
}

