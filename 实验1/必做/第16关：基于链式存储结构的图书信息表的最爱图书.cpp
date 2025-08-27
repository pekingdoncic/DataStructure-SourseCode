#include<iostream>
#include<string.h>
#include<iomanip>
#define OK 1
#define ERROR 0
#define OVERFLOW -2
using namespace std;
typedef struct
{//图书信息定义
    char no[20];    //图书ISBN
    char name[50];   //图书名字
    float price;   //图书价格
}Book;
typedef struct LNode
{//图书信息表的链式存储结构
    Book data;    	   //结点的数据域
    int length;       //链表的表长，即图书表中图书个数
    struct LNode *next; //指针域
}LNode,*LinkList;
int FindFavorite_L(LinkList &L)
{//查找的最爱图书并输出数据
	int m;
	cin>>m;
	char name[m][50];
	for(int i=0;i<m;i++)
		cin>>name[i];
	LinkList p=L->next;
	for(int i=0;i<m;i++)
	{
		int flag=0;
		p=L->next;
		while(p)
		{
			if(strcmp(p->data.name,name[i])==0)
			{
				flag++;
			}
			p=p->next;
		}
		if(flag==0)
		{
			cout<<"Sorry，there is no your favourite!"<<endl;
		}
		else
		{
			cout<<flag<<endl;
			p=L->next;
			while(p)
			{
				if(strcmp(p->data.name,name[i])==0)
				{
					cout<<p->data.no<<" "<<p->data.name<<" "<<fixed<<setprecision(2)<<p->data.price<<endl;
				}
				p=p->next;	
			}
		}
	}
	return OK;  
}

int InitList_L(LinkList &L)
{//构造一个空的单链表L
    L=new LNode;
    L->next=NULL;
    return OK;
}
int Input_L(LinkList &L)
{//链表的输入
    LinkList p=L;      //初始化p指向链表的头结点
    int n;
    cin>>n;
    while(n--)             	     //后插法创建链表
    {
        LinkList q=new LNode;        //生成新结点*q
        cin>>q->data.no>>q->data.name>>q->data.price;//输入数据
        q->next=NULL;                                 //尾指针置为NULL
        p->next=q;                   //将新结点*q插入尾结点*p之后
        p=q;                         //更新指针p，将p指向新的尾结点*q
    }
    return OK;
}
int main()
{
    LinkList L;                         //定义一个LinkList类型的变量L
    InitList_L(L);                    	//初始化一个空的链表L
    Input_L(L);                        	//输入链表数据
    FindFavorite_L(L);                	//查找的最爱图书并输出数据
    return 0;
}
