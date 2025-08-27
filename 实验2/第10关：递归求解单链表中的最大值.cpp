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
	LinkList p=L;
	for(int i=0;i<n;i++)
	{
		LinkList q=new LNode;
		q->next=NULL;//注意，这里如果不加这条语句，会成为野指针！让程序崩溃！ 
		cin>>q->data;
		p->next=q;
		p=q;	
	} 
//	L=new LNode;
//	L->next=NULL;
//	LinkList p=L;
//	for(int i=0;i<n;i++)
//	{
//		LinkList q=new LNode;
//		q->next=NULL;
//		cin>>q->data;
//		p->next=q;
//		p=q;
//	}
}
//int GetMax(LinkList L)
//{//递归求解单链表中的最大值
////    LinkList p=L;
//    int max=L->data;
//    if(L->next==NULL)
//    {
//    	return L->data;
//    }
//    else
//    {
//    	max=GetMax(L->next);
//    	if(max<L->data)
//    		max=L->data;
//    	return max;	
//	}
//}
int GetMax(LinkList L){
	int max=L->data;
	if(L->next==NULL)
		return L->data;
	else{
		int m=GetMax(L->next);
		if(m>max)
			max=m;
		return max;
	}	
}
void show(LinkList L)
{
	while(L->next)
	{
		cout<<L->data<<" ";
		L=L->next;
	}
	cout<<L->data<<endl;
}
int main()
{
    int n;
    while(cin>>n)
    {
        if(n==0) break;
        LinkList L;
        CreateList_R(L,n);
        L=L->next;    //指向首元结点
//        show(L); 
        cout<<GetMax(L)<<endl;
    }
    return 0;
}
