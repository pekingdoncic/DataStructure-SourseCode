#include <iostream>
using namespace std;
typedef struct LNode
{
    char data;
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
void CreateList_H(LinkList &L,int n){
		L=new LNode;
		L->next=NULL;
		while(n--){
			LinkList q=new LNode;
			cin>>q->data;
			q->next=L->next;
			L->next=q;
		}
}
void FindSuffix(LinkList str1, LinkList str2, int n, int m)
{//查找两个单词链表共同后缀的起始结点    直接输出字母
    //先来一遍头插法！
//	LinkList l1,l2,p,q,r,t;
//	l1=new LNode;
//	l1->next=NULL;
//	l2=new LNode;
//	l2->next=NULL;
//	p=str1->next;
//	q=str2->next;
//	while(n--)
//	{
////		p=new LNode;
////		cin>>p->data;
//		p->next=l1->next;
//		l1->next=p;
//		p=p->next;
//	} 
//	while(m--)
//	{
//		q->next=l1->next;
//		l1->next=q;
//		q=q->next;
//	} 
//	t=l1->next;
//	r=l2->next;
//	while(t||r)
//	{
//		if(t->next->data==r->next->data)
//		{
//			t=t->next;
//			r=r->next;
//		}
//		else
//		{
//			cout<<t->data<<endl;
//			break;
//		}
//	}
	LinkList lo,sh;
	int k;
	if(n>m)
	{
		lo=str1->next;
		sh=str2->next;
		k=n-m;
	}
	else
	{
		lo=str2->next;
		sh=str1->next;
		k=m-n;
	}
	while(k--)
	{
		lo=lo->next;
	}
	while(lo)
	{
		if(lo->data==sh->data)
		{
			cout<<lo->data<<endl;
			break;
		}
		else
		{
			lo=lo->next;
			sh=sh->next;
		}	
	}
}

//前插法求共同后缀！ 
//void FindSuffix(LinkList str1, LinkList str2, int n, int m){
//	LinkList p1,p2,m1,m2;
//	p1=new LNode;
//	p1->next=NULL;
//	p2=new LNode;
//	p2->next=NULL;
//	str1=str1->next;
//	str2=str2->next;
////	cout<<str1->data<<endl;
////	cout<<str2->data<<endl;
//	while(n--){
//		LinkList q=new LNode;
//		q->data=str1->data;
//		//cout<<str1->data<<endl;
//		q->next=p1->next;
//		p1->next=q;
//		str1=str1->next;
//	}
//	while(m--){
//		LinkList q=new LNode;
//		q->data=str2->data;
//		q->next=p2->next;
//		p2->next=q;
//		str2=str2->next;
//		}
//		m1=p1->next;
//		while(m1){
//			if(m1->next==NULL)
//			cout<<m1->data<<endl;
//			else
//				cout<<m1->data;
//			m1=m1->next;	
//		}
//		m2=p2->next;
//		while(m2){
//			if(m2->next==NULL)
//				cout<<m2->data<<endl;
//				else
//					cout<<m2->data;
//				m2=m2->next;
//		}
//	while(p1&&p2){
//		if(p1->next->data!=p2->next->data)
//		{
//			cout<<p1->data<<endl;
//		break;
//		}
//		p1=p1->next;
//		p2=p2->next;
//	}	
////	while(str1&&str2){
////		if(str1->next->data!=str2->next->data)
////		{
////			cout<<str1->data<<endl;
////			break;
////		}
////		str1=str1->next;
////		str2=str2->next;
////	}
//}
int main()
{
    int n,m;
    while(cin>>n>>m)
    {
        if(n==0&&m==0) break;
        LinkList str1,str2,p;
        CreateList_R(str1,n);
        CreateList_R(str2,m);
        FindSuffix(str1,str2,n,m);
    }
    return 0;
}
