#include <iostream>
using namespace std;
typedef struct LNode
{
    int data;
    struct LNode* next;
}LNode, * LinkList;
void print(LinkList L,int m){
	while(L&&m--){//循环列表输出的时候容易无限循环！需要再添加条件结束！ 
		cout<<L->data<<" ";
	L=L->next;
	}
	cout<<endl;
}
//void CreateCirList(LinkList& L, int m)
//{  //需要构建循环链表才可！ 
//   L=new LNode;
//   L->data=1;
//   L->next=L;
//   LinkList q=L;
//   for(int i=2;i<=m;i++)
//   {
//       LinkList p=new LNode;
//       p->data=i;
//       p->next=NULL;
//       q->next=p;
//       q=p;
//   }
//   q->next=L;
//   L=q;
//}
void CreateCirList(LinkList& L, int m){
	L=new LNode;
	L->data=1;
	L->next=L;
	LinkList q=L;
	for(int i=2;i<=m;i++){
		LinkList p=new LNode;
		p->data=i;
		p->next=NULL;
		q->next=p;
		q=q->next;
	}
	q->next=L;
	L=q;//这里要有这个语句，让L指向末尾的元素，不然开始循环的时候就有问题！ 
	//print(L);
}
//void MonkeyKing(LinkList& L, int n)
//{
//    while(L->next!=L)		
//    {
//    for(int i=1;i<n;i++)	
//        L=L->next;
//   	LinkList p=L->next;	
//        cout<<p->data<<" ";	
//        L->next=p->next;	
//        delete(p);		
//    }
//    cout<<L->data<<endl;	
//}
void MonkeyKing(LinkList& L, int n){
	while(L->next!=L){
		for(int i=1;i<n;i++){
			L=L->next;//假如间隔是3，就循环俩次！ 
		//	cout<<"i: "<<i<<endl;
		}
		LinkList p=L->next;
		cout<<p->data<<" ";
		L->next=p->next;
		delete (p);
	}
	cout<<L->data<<endl; 
}
int main()
{
    int m,n;
    while(cin>>m>>n)
    {
        if(n==0&&m==0) break;
        LinkList L;
        CreateCirList(L,m);
        print(L,m);
        MonkeyKing(L,n);
    }
//	cin>>m;
//	LinkList L;
//	CreateCirList(L,m);
//	print(L,m);
    return 0;
}
