#include <iostream>
using namespace std;
typedef struct LNode
{
    int data;
    struct LNode* next;
}LNode, * LinkList;

void CreateList_R(LinkList& L, int n)
{// 尾插法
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

void Inverse(LinkList& L)
{//逆置带头结点的单链表L
	LinkList p=L->next,q;
	L->next=NULL;
	while(p)
	{
		q=p->next;
		p->next=L->next;
		L->next=p;
		p=q;
	}
//这种算法就是利用了L头结点也存了数据 了！ 
//	LinkList p, q;
//		p=L->next;
//		L=NULL;
//		while (p)
//		{
//			q = p;
//			p = p->next;
//			q->next = L;
//			L = q;
//		} 

//   LinkList Temp, Prev,p;  
//    Prev = NULL; 
//	p=L;
//    while(L)  
//    {  
//        Temp = L->next;  
//        L->next = Prev;  
//        Prev = L;  
//        L=Temp;  
//    }  
}

void PrintList(LinkList &L)
{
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
        LinkList L=new LNode;
        CreateList_R(L,n);
        Inverse(L);
        PrintList(L);
    }
    return 0;
}

