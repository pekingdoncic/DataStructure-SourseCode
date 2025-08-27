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
//void Decollate(LinkList &L, LinkList &L1)
//{//奇偶链表的分割
////奇数节点存在L1中，偶数节点存在L中！ 
////	LinkList p=L->next;
////	LinkList h=L;
////	LinkList oddh=p->next;//第一个偶节点！ 
////	h->next=oddh;//第一个偶节点由L指向！ 
////	LinkList even=p;
////	even->next=NULL;
////	LinkList odd=oddh;
////	odd->next=NULL;
////	LinkList q=L1;
////	q->next=even;
////	int num=1;
////	while(p)
////	{
////		if(num%2==0)
////		{
//////			odd->next=p;
//////			odd=odd->next;
//////			odd->next=NULL;
////			p=p->next;
////		}
////		else
////		{
////			cout<<"2"<<endl;
////			even->next=p;
////			even=even->next;
////			even->next=NULL;
////			p=p->next;
////		}
////		num++;
////	}
////	even->next=oddh;
//	
//	LinkList even,odd,p;
//	p=L->next;
// 	even=new LNode;
// 	odd=new LNode;
// 	even->next=NULL;
// 	odd->next=NULL;
// 	LinkList evenh=even;
//	LinkList oddh=odd;
// 	int i=1;
//	while(p)
//	{	
//		if (i %2!=0)// 奇
//		{
//			even->next = p;
//			even = p;		
//		}
//		else
//		{
//			odd->next = p;
//			odd = p;
//		}
//		p=p->next;
//		i++;
//	}
//	even->next = NULL;
//	odd->next = NULL;
//	L1->next=evenh->next;
//	even->next=oddh->next;
//}
void Decollate(LinkList &L, LinkList &L1){
	LinkList even,odd,evenhead,oddhead,p;
	even=new LNode;
	even->next=NULL;
	odd=new LNode;
	odd->next=NULL;
	p=L->next;
	evenhead=even;
	oddhead=odd;
	int i=1;
	while(p){
		if(i%2!=0){
			odd->next=p;
			odd=odd->next;
		}
		else{
			even->next=p;
			even=even->next;
		}
		p=p->next;
		i++;
	}
	odd->next=NULL;//注意，这里不写的话会无限循环！ 
	even->next=NULL;
	L1->next=oddhead->next;//搞清楚是奇数还是偶数的指针！ 
	odd->next=evenhead->next;
}
void PrintList(LinkList L)
{//依次输出链表中的数据
    LinkList p = L->next;
    while (p)
    {
        if (p->next != NULL) cout << p->data << " ";
        else cout << p->data;
        p = p->next;
    }
    cout << endl;
}
int main()
{
	int n;
	while(cin>>n)
	{
		if(n==0) break;
		LinkList L=new LNode;
        CreateList_R(L,n);
        LinkList L1=new LNode;    //申请新链表L1
        L1->next=NULL;
        Decollate(L,L1);      //奇偶链表的分割
//        PrintList(L);
		PrintList(L1);
	}
	return 0;
}
/*#include<string>
#include<iostream>
#include<map>
#include<vector>
#include<cmath>
#include<set>
#include<algorithm>
using namespace std;
typedef struct LNode
{
	int data;
	LNode* next;
}*linklist, LNode;
void TailInsert(linklist& ji, linklist &ou,int n)
{
	ji = new LNode;
	ji->next = NULL;
	ou = new LNode;
	ou->next = NULL;
	linklist r1 = ji, r2 = ou;
	for (int i = 1; i <= n; i++)
	{
		linklist p = new LNode;
		cin >> p->data;
		if (i % 2 != 0)// 奇
		{
			r1->next = p;
			r1 = p;		
		}
		else
		{
			r2->next = p;
			r2 = p;
		}
	}
	r1->next = NULL;
	r2->next = NULL;
}
void Show(linklist ji,linklist ou)
{
	linklist p = ji->next;
	while (p)
	{
		cout << p->data;
		if (p->next)
			cout << " ";
		p = p->next;
	}
	p = ou->next;
	if (p)
		cout << " ";
	while (p)
	{
		cout << p->data;
		if (p->next)
			cout << " ";
		p = p->next;
	}
}
int main()
{
	int n;
	cin >> n;
	while (n)
	{
		linklist ji,ou;
		TailInsert(ji,ou,n);
		Show(ji,ou);
		cout << endl;
		cin >> n;
	}
	return 0;
}*/
