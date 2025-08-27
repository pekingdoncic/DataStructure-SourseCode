 // ex3.cpp : 定义控制台应用程序的入口点。
#include <iostream>
#include<string.h>
using namespace std;
//#define MAXSIZE 10

//注意队列的指针！头指针指向队头元素，尾指针指向队尾元素的下一个！ 
int MAXSIZE;//全局变量
typedef struct{
	int *base;
	int front;
	int rear;   /* 队列的头、尾指针 */
}Deque;


//将元素x从队头入队，如果队满输出提示，元素入队
void Push(int x, Deque &D)
{//标答是先移动指针，在添加元素！
	if((D.rear+1)%MAXSIZE==D.front){
		cout<<"Deque is Full!"<<endl;
		return;
	}	
	D.front=(D.front-1+MAXSIZE)%MAXSIZE;
	D.base[D.front]=x;
	//cout<<"之前：frout: "<<D.front<<" rear: "<<D.rear<<endl;
	//cout<<"之后：frout: "<<D.front<<" rear: "<<D.rear<<endl; 
}

//将队头元素出队,如果队空输出提示，否则输出对应元素
void Pop(Deque &D)
{//标答是先提取元素，再出队！ 
	if(D.rear==D.front){
		cout<<"Deque is Empty!"<<endl;
		return;
	}
//	cout<<"之前：frout: "<<D.front<<" rear: "<<D.rear<<endl; 
//	cout<<"在前： "<<D.base[D.front]<<" is out"<<endl;	
	int e=D.base[D.front];
	cout<<e<<" is out"<<endl; 
	D.front=(D.front+1)%MAXSIZE;
//	cout<<"之后：frout: "<<D.front<<" rear: "<<D.rear<<endl; 
//	cout<<"在后： "<<D.base[D.front]<<" is out"<<endl;	
}

//将元素x从队尾入队，如果队满则输出提示
void Inject(int x, Deque &D)
{//标答是先入队，再移动指针！ 
	if(D.front==(D.rear+1)%MAXSIZE){
		cout<<"Deque is Full!"<<endl;
		return;
	}
	D.base[D.rear]=x;
//	cout<<"之前：frout: "<<D.front<<" rear: "<<D.rear<<endl; 
	D.rear=(D.rear+1)%MAXSIZE;
//	cout<<"之后：frout: "<<D.front<<" rear: "<<D.rear<<endl; 
}
//从队尾出队,如果队空则输出提示，否则输出对应的元素，
void Eject(Deque &D)
{//标答是先移动指针，再出元素！ 
	if(D.rear==D.front){
		cout<<"Deque is Empty!"<<endl;
		return; 
	}	
//	cout<<"之前：frout: "<<D.front<<" rear: "<<D.rear<<endl; 
//	cout<<"在前： "<<D.base[D.rear]<<" is out"<<endl;	
	D.rear=(D.rear-1+MAXSIZE)%MAXSIZE;
	int e=D.base[D.rear];
	cout<<e<<" is out"<<endl;
//	cout<<"之后：frout: "<<D.front<<" rear: "<<D.rear<<endl; 
//	cout<<"在后： "<<D.base[D.rear]<<" is out"<<endl;	
}

//初始化
int InitDeque(Deque &D)
{//构造一个空队列Q
	D.base = new int[MAXSIZE];          //为队列分配一个最大容量为MAXSIZE的数组空间
	if (!D.base)
		return 0;            //存储分配失败
	D.front = 0;
	D.rear = 0;
	return 1;
}

int GetOp(char op[20]){/* 裁判实现，细节不表 */
	if (strcmp(op, "Push") == 0)
		return 1;
	if (strcmp(op, "Pop") == 0)
		return 2;
	if (strcmp(op, "Inject") == 0)
		return 3;
	if (strcmp(op, "Eject") == 0)
		return 4;
	if (strcmp(op, "End") == 0)
		return 5;
	return 0;
};
//输出队列元素
void PrintDeque(Deque D){
	int front = D.front;
	cout << "Inside Deque: ";
	while (front != D.rear) {
		cout << D.base[front];
		if (front != (D.rear - 1 + MAXSIZE) % MAXSIZE) {
			cout << " ";
		}
		front = (front + 1) % MAXSIZE;
	}
	cout << endl;
};

int main()
{
	int x;//入队的元素
	Deque D;
	cin >> MAXSIZE;
	InitDeque(D);//初始化双端队列
	char op[20];//操作名称
	int done = 1; 	
	while (done) {
		cin >> op;//输入操作名称
		switch (GetOp(op)) {
		case 1: //队头入队
			cin >> x;
			Push(x, D);
			break;
		case 2://队头出队
			Pop(D);
			break;
		case 3: //队尾入队
			cin >> x;
			Inject(x, D);
			break;
		case 4://队尾出队
			Eject(D);
			break;
		case 5:
			PrintDeque(D);
			done = 0;
			break;
		case 0:
			done = 0;
			break;
		}
	}
	return 0;
}
