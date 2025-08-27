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

int MaxData(LinkList L)
{//确定单链表中值最大的结点
    LinkList p=L->next;
    int max=p->data;
    while(p)
    {
    	if(max<p->data)
    		max=p->data;
    	p=p->next;
//    	cout<<max<<endl;
	}
	return max; 
}
int main()
{
    int n;
    while(cin>>n)
    {
        if(n==0) break;
        LinkList L=new LNode;
        CreateList_R(L,n);
        cout<<MaxData(L)<<endl;
    }
    return 0;
}


