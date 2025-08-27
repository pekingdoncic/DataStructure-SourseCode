#include<iostream>
using namespace std;
typedef struct DuLNode
{
	int data;
	struct DuLNode* next;
	struct DuLNode* prior;
}DuLNode, * DuLinkList;
void CreateList(DuLinkList& L, int n)
{//建立双向循环链表
    L=new DuLNode;
    L->next=NULL;
	DuLinkList H=L;	
	L->prior=L;
	L->next=L;
	while(n--)
	{
		DuLinkList p=new DuLNode;
		cin>>p->data;
		p->next=L->next;
		L->next=p;
		p->prior=L;
		//p->next->prior=p;
		L=p;
	}
	L=H;
}

void Exchange(DuLinkList& L, int loc)
{//双向循环链表中结点的交换
	DuLinkList p=L;
    DuLinkList q;
    while(loc--)//注意，需要让这个指针遍历到尾部的位置这个程序才能正常运行！ 
    	p=p->next;
    q = p->prior;
	q->prior->next = p;		//∥p的前驱的前驱之后继为p
	p ->prior = q->prior;		//∥p的前驱指向其前驱的前驱。
	q->next = p->next;		//∥p的前驱的后继为p的后继。
	q->prior = p;			//	∥p与其前驱交换
	p->next->prior = q;		//∥p的后继的前驱指向原p的前驱
	p->next = q;		
}
void PrintList(DuLinkList &L)
{//依次输出链表中的数据
    DuLinkList p=L->next;
	while(p->next&&p->next!=L)
	{
		cout<<p->data<<" ";
		p=p->next;
	}
	cout<<p->data<<endl;
}
int main()
{
	int n;
	while(cin>>n)
	{
	 	if(n==0) break;
	 	DuLinkList L;
	 	CreateList(L,n);
	 	int loc;
		cin>>loc;
		if(n==1)          //链表仅有一个元素时输出其自身
		{
			cout<<L->next->data<<endl;
			continue;
		}
		Exchange(L,loc);
		PrintList(L);
	}
	return 0;
}
