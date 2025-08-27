/*#include<iostream>
using namespace std;
typedef struct LNode
{
    int data;
    struct LNode *next;
}LNode,*LinkList;
void CreatList(LinkList &p)
{    //递归创建链表
	int flag=0;
	if(flag=0)
	{
		p=new LNode;
		p->next=NULL;
		flag=1;
	}
	
	LinkList r=p;	
	if(r==NULL)
		return;
	else
	{ 
		LinkList l=new LNode;	
		cin>>l->data;
	if(l->data==0)
	 	return;
	else
		l->next==NULL;
		r->next=l; 
		r=l;
		CreatList(r);
		cout<<r->data<<"  ";
		
	}
}
/*void InitList(LinkList &p)
{
	p=new LNode;
	p->next=NULL;
	return;
}*/
/*void PrintList(LinkList p)
{
	LinkList r=p->next;
	if(r==NULL)
		return;
	else
	{
		cout<<r->data<<"  ";
	PrintList(r->next);	
	}
}
int main()
{
	LinkList L;
//	InitList(L);
	CreatList(L);
//	PrintList(L);
	return 0;
}*/
#include<iostream>
using namespace std;
typedef struct LNode
{
    int data;
    struct LNode *next;
}LNode,*LinkList;
void CreatList(LinkList &p)
{    //递归创建链表
	static int flag;
	if(flag==0)
	{
		p=new LNode;
	p->next=NULL;
	flag=1;
	} 
    LinkList r=p;	
	if(r==NULL)
		return;
	else
	{ 
		LinkList l=new LNode;	
		cin>>l->data;
	if(l->data==0)
	 	return;
	else//还是用头插法！ 
//		l->next=p->next;
//		p->next=l;
		l->next=NULL;
		r->next=l;
		r=l;
		CreatList(r);
		cout<<r->data<<"  ";//这样写没有遍历！ 
	}
	
}
void InitList(LinkList &p)
{
	p=new LNode;
	p->next=NULL;
	return;
}
void PrintList(LinkList p)
{
	//LinkList r=p->next;
	if(p->next==NULL)
		return;
	else
	{
		cout<<p->next->data<<"  ";
	PrintList(p->next);	
	}
}
int main()
{
	LinkList L;
	//InitList(L);
	CreatList(L);
//	PrintList(L);
	return 0;
}


