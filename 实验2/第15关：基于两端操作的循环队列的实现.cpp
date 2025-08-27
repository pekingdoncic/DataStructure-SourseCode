#include<iostream>
using namespace std;
#define MAXSIZE 100
#define OK 1
#define ERROR 0
#define OVERFLOW -2
typedef int Status;
typedef struct
{
	int* base;
	int front;
	int rear;
}SqQueue;
Status InitQueue(SqQueue& Q)
{//构造一个空队列Q
	Q.base=new int [MAXSIZE];
	if(!Q.base)
		exit(OVERFLOW);
	Q.front=Q.rear=0;//记住，一定是这样写！记住了！ 
	return OK;
}
Status EnQueue(SqQueue& Q, int e)
{//在Q的队头插入新元素e
 
//	if((Q.rear+1)%MAXSIZE==Q.front)
//		return OVERFLOW;
//	Q.base[Q.rear]=e;
//	Q.rear=(Q.rear+1)%MAXSIZE;
//	return OK;
	if((Q.rear+1)%MAXSIZE==Q.front)
		return ERROR;
	Q.base[Q.front]=e;
	Q.front=(Q.front-1+MAXSIZE)%MAXSIZE;//方向是反的，所以是-1！ 
	return OK;
}
Status DeQueue(SqQueue& Q)
{//删除Q的队尾元素，用e返回其值
//	if(Q.rear==Q.front)
//		return ERROR;
//	int e=Q.base[Q.front];
//	Q.front=(Q.front+1)%MAXSIZE;
//	return OK;
	if(Q.front==Q.rear)
		return ERROR;
	int e=Q.base[Q.rear];
	Q.rear=(Q.rear-1+MAXSIZE)%MAXSIZE;
	return e;
}
int main()
{
	int n;
	while(cin>>n&&n!=0)
	{
		SqQueue Q;
		InitQueue(Q);          //初始化循环队列
		for(int i=0;i<n;i++)
		{//n个元素入队
			int x;cin>>x;
			EnQueue(Q,x);
		}
		for(int i=0;i<n-1;i++)
			cout<<DeQueue(Q)<<" ";
		cout<<DeQueue(Q)<<endl;
	}
	return 0;
}
/*#include<iostream>
using namespace std;
#define MAX 100
#define OK 0
#define OVERFLOW -1
#define ERROR -2
typedef struct
{
	int *base;
	int front;
  	int rear;
}SqQueue;
int InitQueue(SqQueue &Q)
{
	Q.base=new int[MAX];
	if(!Q.base) return OVERFLOW;
	Q.front=Q.rear=0;
	return OK;
}									
int EnQueue(SqQueue& Q,int e)
{
	if(Q.rear==(Q.front-1+MAX)%MAX)
		return ERROR;
	Q.base[Q.front]=e;
	Q.front=(Q.front-1+MAX)%MAX;
	return OK;
}
int DeQueue(SqQueue &Q)
{
	if(Q.front==Q.rear)
		return ERROR;
	int e=Q.base[Q.rear];
	Q.rear=(Q.rear-1+MAX)%MAX;
	return e;
}
int main()
{
	int n;
	while(cin>>n&&n!=0)
	{
		SqQueue Q;
		InitQueue(Q);
		for(int i=0;i<n;i++)
		{
			int x;cin>>x;
			EnQueue(Q,x);
		}
		for(int j=0;j<n-1;j++)
			cout<<DeQueue(Q)<<" ";
		cout<<DeQueue(Q)<<endl;
	}
	return 0;			
}*/

