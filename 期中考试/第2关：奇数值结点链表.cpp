#include <stdio.h>
#include <stdlib.h>
#include "iostream"
using namespace std;

struct LNode {
	int data;
	struct LNode *next;
};
typedef LNode* PtrLNode;

void read(){
	int x;
	while(cin>>x){
		if(x==-1){
			break;
		}
		else{
			cout<<"x: "<<x<<endl;
		}
	}
}
PtrLNode readlist()
{
//根据读入数据创建的链表
	int x;
	PtrLNode L,q;
	L=new LNode;		
	L->next=NULL;
	q=L;//要在外面声明！ 
	while(cin>>x)
	{
		if(x!=-1)
		{
				
//			cout<<"1"<<endl; 	
			PtrLNode p=new LNode;
			p->data=x;
			p->next=q->next;
			q->next=p;
			q=q->next;
//cout<<"x: "<<x<<endl;
		}
		else
			break;//这块ifelse语句判断时候出去就让我改了好一阵！	
	}
	return L;
}
PtrLNode getodd(PtrLNode &L)
{
//将L中奇数点拿出来构成的新链表
	PtrLNode odd,oddhead;
	odd=new LNode;
	odd->next=NULL;
	oddhead=odd;
	PtrLNode p;
	p=L; 
    while(p->next)//p/p->next!这里刚才卡了一下！ 
	{
    	if(p->next->data%2!=0){
		PtrLNode q=p->next;
			p->next=q->next;
			odd->next=q;
			odd=q;
		}
		else{
		p=p->next;	//这块这个p=p->next是放在分支中的！这块没写对让我的结果一直中间跳指针！ 
		}
	}
	//cout<<odd->data<<endl;
	odd->next=NULL;//这块不指向null，就连着之后的指针都输出出来了！ 
	return oddhead;
}

void printlist(PtrLNode L)
{
	PtrLNode p = L->next;
	while (p) {
		printf("%d ", p->data);
		p = p->next;
	}
	printf("\n");
}

int main()
{
	PtrLNode L,Odd;
	L = readlist();
	Odd = getodd(L);
	printlist(Odd);
	printlist(L);
//read();
	return 0;
}
