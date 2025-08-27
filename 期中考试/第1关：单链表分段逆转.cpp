#include "iostream"

#define OK 1
#define ERROR 0
#define OVERFLOW -2
using namespace std;

typedef struct LNode {
	int data; /* 存储数字 */
	LNode *next; /* 指向下一个结点的指针 */
}*PtrToNode;

typedef PtrToNode List;
void PrintList(List &L)
{
	//按顺序输出链表
	List p;
	p = L->next;
	while (p)
	{
		cout<<p->data<<" ";
		p = p->next;
	}
	cout<<endl;

}
void K_Reverse(List &L, int K)
{
	//统计长度 
	int len=0;
	List q=L->next;
   while(q)
   {
   		q=q->next;
   		len++;
   }
//   cout<<len<<endl;
	q=L;
	for(int i=0;i<len;i+=K)
	{
		if(i+K<len)
		{
			for(int z=1;z<K;z++)
			{
				//TODO
				List p=q->next;
				//cout<<"循环前:p "<<p->data<<endl;
				for(int j=1;j<z;j++){
					//TODO
					p=p->next;
				}
				//cout<<"循环后:p "<<p->data<<endl;
				List r=p->next;
				//cout<<"r: "<<r->data<<endl;
				p->next=r->next;
				r->next=q->next;
				q->next=r;
				//cout<<"L->next: "<<L->next->data<<endl;
				PrintList(L);
			}
			for(int x=0;x<K;x++){
				//TODO
				q=q->next;
			}	
		}
		//cout<<"i: "<<i<<" K: "<<K<<endl;
	}
}
List ReadInput(int num)
{	
	//读入链表数据
	int i;
	List L, p, rear;
	L = new LNode;
	L->next= NULL;
	rear = L;//链表尾
	for (i = 0; i<num; i++)
	{
		p = new LNode();
		cin >> p->data;
		p->next = NULL;
		rear->next = p;
		rear = p;
	}
	return L;
}


int main()
{
	List L;  //定义一个链表L
	int num;
	cin >> num;
	L = ReadInput(num);
	int K;
	cin >> K;
	K_Reverse(L, K);
	PrintList(L);
	return 0;
}
