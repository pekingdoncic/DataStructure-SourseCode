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
void DeleteMinMax(LinkList& L, int mink, int maxk)
{//删除链表中满足区间值的结点
//     LinkList p=L->next;
//    LinkList pre,q,s;
//    while(p&&p->data<mink)
//    {
//        pre=p;
//        p=p->next;
//    }
//    if(p)
//    {
//        while(p&&p->data<=maxk)
//        {
//            p=p->next;
//        }
//        q=pre->next;
//        pre->next=p;
//        while(q!=p)
//        {
//            s=q->next;
//            delete q;
//            q=s;
//        }
//    }                	//输入最大和最小值    
    LinkList p=L;                	//p指向L的头结点，不能指向首元结点
    while(p->next)                	//要删除结点，则需指向该结点的前一个结点
    {
        if(mink<=p->next->data&&p->next->data<=maxk)
        {
            LinkList q=p->next;        	//先保留待删除结点的地址
            p->next=p->next->next;    	//将待删除结点的下一个结点插在p后面
            delete(q);                	//释放该结点，删完后不用更新指针p，因为下个结点可能也需删除
        }
        else
            p=p->next;                	//p的下一个结点不用删除时，p才指向下一个结点
    }
}

void PrintList(LinkList &L)
{//打印依次输出链表中的数据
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
        LinkList L;
        CreateList_R(L,n);
        int mink,maxk;
        cin>>mink>>maxk;
        DeleteMinMax(L,mink,maxk);
        PrintList(L);
    }
    return 0;
}

/*#include<iostream>
#include<string>
using namespace std;
typedef struct LNode
{
    int data;                    	//数据域
    struct LNode *next;            	//指针域
}LNode,*LinkList;
void InitList(LinkList &L)        	//注意引用&符号：形参变化，改变实参
{
      L=new LNode;                	//给指针L分配地址
    L->next=NULL;                	//处理头结点L的指针域
}
void Input(LinkList &L,int n)    	//注意引用&符号：形参变化，改变实参
{
    LinkList p=L;                	//指针p指向L的尾结点
    while(n--)                    	//尾插法
    {
        LinkList q=new LNode;    	//定义新结点并分配地址
        cin>>q->data;            	//输入数据
        q->next=NULL;            	//处理新节点q的指针域
        p->next=q;                	//将新节点q插在尾结点p的后面
        p=q;                    	//更新指针p，指向新的尾结点
    }
}
void Delete(LinkList &L)        	//注意引用&符号：形参变化，改变实参
{
    int min,max;
    cin>>min>>max;                	//输入最大和最小值    
    LinkList p=L;                	//p指向L的头结点，不能指向首元结点
    while(p->next)                	//要删除结点，则需指向该结点的前一个结点
    {
        if(min<=p->next->data&&p->next->data<=max)
        {
            LinkList q=p->next;        	//先保留待删除结点的地址
            p->next=p->next->next;    	//将待删除结点的下一个结点插在p后面
            delete(q);                	//释放该结点，删完后不用更新指针p，因为下个结点可能也需删除
        }
        else
            p=p->next;                	//p的下一个结点不用删除时，p才指向下一个结点
    }
}
void Output(LinkList L)                
{
    LinkList p=L->next;                	//指针p指向L的首元结点
    while(p->next)                    	//当p的下一个结点存在时，输出数据
    {
        cout<<p->data<<" ";
        p=p->next;
    }
    cout<<p->data<<endl;            	//最后一个数据后面输出回车而非空格或者空格加回车
}
int main()
{
    int n;
    while(cin>>n&&n!=0)
    {
        LinkList L;                	//定义:LinkList类型的指针
        InitList(L);            	//创建:初始化,分配地址
        Input(L,n);                	//输入数据
        Delete(L);                	//删除范围内的结点
        Output(L);                	//输出删除后的链表
    }
    return 0;
}*/

