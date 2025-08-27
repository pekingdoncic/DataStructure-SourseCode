#include<iostream>
using namespace std;
typedef int Status;
typedef struct QNode
{//队列的链式存储结构
    int data;
    struct QNode* next;
}QNode, * QueuePtr;
typedef struct
{
    QueuePtr rear;    //只设一个队尾指针
}LinkQueue;
Status EmptyQueue(LinkQueue Q)
{//判断队列是否为空，空返回1，否则返回0
//队列只有一个头结点，即当头结点的指针域指向自己时，队列为空
	if(Q.rear->next==Q.rear)
	   return 1;
	else
	   return 0;
}
void EnQueue(LinkQueue& Q, int e)
{//入队，插入元素e为Q的新的队尾元素
//    QueuePtr p=new QNode;
//	p->data=e;
//	p->next=Q.rear->next;//注意，成员是用.！而不是用箭头！ 
//	//Q.rear=p;//注意把Q.rear指针移到下一位 
//	Q.rear->next=p;
//	Q.rear=p;
	QueuePtr p=new QNode;
	p->data=e;
	p->next=Q.rear->next;
	Q.rear->next=p;
	Q.rear=Q.rear->next;
}
void DeQueue(LinkQueue& Q)
{//出队，输出Q的队头元素值，后将其删除
   QueuePtr p=Q.rear->next->next;//有一个头结点存在，那个结点里面没有值！ 
	cout<<p->data<<" ";
	Q.rear->next->next=p->next;
//	cout<<endl;
	if(p==Q.rear) //注意，不可以是Q.rear->next!这里是尾指针指向首元节点！ 
	{ 
		cout<<"p->data: "<<p->data<<endl;
		cout<<"Q.rear: "<<Q.rear->data<<endl; 
		Q.rear=Q.rear->next;//进行这部操作的目的是要让Q。rear指针指向头结点！因为不这样的话rear指针指向的是首元结点，但是已经被删除了，然后就出现问题！ 
	}
		
	delete p;
}
void show(LinkQueue Q,int n){
	n++;
	while(n--){
		cout<<Q.rear->data<<" ";
		Q.rear=Q.rear->next;
	}
	cout<<endl;
	
}
int main()
{
	int n,m;
	while(cin>>n>>m)
	{
		if(n==0&&m==0) break;
		LinkQueue Q;           //初始化一个带头结点的循环链表
		Q.rear=new QNode;
        Q.rear->next=Q.rear;
		int n1=n;
		while(n--)
		{//n个元素入队
			int e;cin>>e;
			EnQueue(Q,e);
		}
		//cout<<"n: "<<n<<endl;
		//show(Q,n1);
		while(m--)            //m个元素出队
			DeQueue(Q);
		if(EmptyQueue(Q))
			cout<<"0"<<endl;
		else
			cout<<"1"<<endl;
	}
	return 0;
}
/*#include<iostream>
#include<stdlib.h>
using namespace std;
typedef struct LNode
{
	int data;
	struct LNode *next;
}LNode,*Queue;
void InitQueue(Queue &Q)
{
	Q=new LNode;
	Q->next=Q;
}
void Push(Queue &Q,int e)
{
	Queue p=new LNode;
	p->data=e;
	p->next=Q->next;
	Q->next=p;
	Q=p;
}
void Pop(Queue &Q)
{
	Queue q=Q->next->next;
	cout<<q->data<<" ";
	Q->next->next=q->next;
	if(q==Q)
		Q=Q->next;
	delete q;
}
int IsEmpty(Queue Q)
{
	return Q->next==Q?1:0;
}
int main()
{
	int n,m;
	while(cin>>n>>m&&n!=0&&m!=0)
	{
		Queue Q;
		InitQueue(Q);
		while(n--)
		{
			int e;cin>>e;
			Push(Q,e);
		}
		while(m--)
			Pop(Q);
		if(IsEmpty(Q))
			cout<<"0"<<endl;		
		else
			cout<<"1"<<endl;
	}
	return 0;
}*/

