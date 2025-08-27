#include <iostream>
using namespace std;
typedef struct LNode
{
    int data;
    struct LNode* next;
}LNode, * LinkList;

//void CreateList_R(LinkList& L, int n)
//{//后插法创建单链表
//   L=new LNode;
//   L->next=NULL;
//   LinkList q=L;
//   while(n--)
//   {
//       LinkList p=new LNode;
//       cin>>p->data;
//       p->next=NULL;
//       q->next=p;
//       q=p;
//   }
//}
void CreateList_R(LinkList& L, int n){
	L=new LNode;
	L->next=NULL;
	LinkList p=L;
	while(n--){
		//TODO
		LinkList q=new LNode;
		cin>>q->data;
		q->next=NULL;
		p->next=q;
		p=p->next;
	}
}
//void Search_k(LinkList L, int k)
//{// 直接输出结果
//	int num=1;
//	LinkList p=L->next;
//	while(p)
//	{
//		p=p->next;
//		num++;
//	}
//	p=L->next;
//	int n=1;
//	while(p)
//	{
//		if(n==num-k)
//			cout<<p->data<<endl;
//		p=p->next;
//		n++;
//	}
//}
void Search_k(LinkList L, int k)
{
	LinkList p,q;
	p=q=L->next;
	while(k--){
		//TODO
		p=p->next;
	}
	while(p){
		p=p->next;
		q=q->next;
	}
	cout<<q->data<<endl;
}
int main()
{
    int n;
    while(cin>>n)
    {
        if(n==0) break;
        LinkList L;
        CreateList_R(L,n);
        int k;
        cin>>k;
        Search_k(L,k);
    }
    return 0;
}
