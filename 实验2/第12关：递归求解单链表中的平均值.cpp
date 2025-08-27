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
   LinkList p=L,q;
   L->next=NULL;
   while(n--)
   {
   	LinkList q=new LNode;
   	//q->next==NULL;//这个小错误太难以察觉了，赋值语句写成了相等语句！下次一定要注意！ 
   	q->next=NULL;
	cin>>q->data;
   	p->next=q;
   	p=q;
   }
}
//double GetAverage(LinkList L, int n)
//{//递归求解单链表中的平均值
//   double ave,sum;
//   if(L->next==NULL)
//   		return L->data;
//   else
//   	{
//   		n--;
//   		return (L->data+GetAverage(L->next,n)*n)/(n+1);
//	}
//}
double GetAverage(LinkList L, int n){
	int sum;
	if(L->next==NULL){
		return L->data;
	}
	else{
		return (L->data/n)+GetAverage(L->next,n);//注意这里average的求法！就与递归求sum一个思路！ 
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
        L=L->next;//L指向首元结点
        //show(L);
        printf("%.2f\n",GetAverage(L,n));//输出保留两位小数
    }
    return 0;
}
