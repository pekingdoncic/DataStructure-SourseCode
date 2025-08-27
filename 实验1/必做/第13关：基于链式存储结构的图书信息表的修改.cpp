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
int AveRevise_L(LinkList &L)
{//计算所有图书的平均价格并修改价格
    float sum=0,ave=0;
    LinkList p=L->next;
    while(p)
    {
    	sum+=p->data.price;
    	p=p->next;
	}
	ave=sum/L->length;
	cout<<fixed<<setprecision(2)<<ave<<endl;
	p=L->next;
	while(p)
	{
		if(p->data.price<45)		
			p->data.price=p->data.price*1.2;
		else
			p->data.price=p->data.price*1.1;
		p=p->next;
	}
}

int InitList_L(LinkList &L)
{//构造一个空的单链表L
    L=new LNode;
    L->next=NULL;
    return OK;
}
int Input_L(LinkList &L)
{//链表的输入
    LinkList p=L;    //初始化p指向链表的头结点
    char no[20];
    char name[50];
    float price;
    while(cin>>no>>name>>price)
    {
        if(strcmp(no,"0")==0&&strcmp(name,"0")==0&&price==0)
            break;   //输入结束标志
        else
        {//后插法创建单链表
            LinkList q=new LNode;       //生成新结点*q
            strcpy(q->data.no, no);      //将结点*q的no部分置为no
            strcpy(q->data.name, name);  //将结点*q的name部分置为name
            q->data.price=price;        //将结点*q的price部分置为price
            q->next=NULL;               //尾指针置为NULL
            p->next=q;                 //将新结点*q插入尾结点*p之后
            p=q;                       //更新p，将p指向新的尾结点*q
        }
    }
    return OK;
}
int  Length_L(LinkList &L)
{//求链表的表长，即图书表中图书个数
    LinkList p=L;                 //初始化p指向链表的头结点
    L->length=0;                  //初始化链表的表长L->length为0
    while(p->next)                //下一个结点存在时
    {
        L->length++;              //链表的表长+1
        p=p->next;                //更新p指针，指向下一个结点
    }
    return OK;
}
int Output_L(LinkList L)
{//链表的输出
    LinkList p=L;		//初始化p指向链表的头结点
    while(p->next)  //下一个结点存在时
    {
        cout<<p->next->data.no<<" "<<p->next->data.name<<" "<<fixed<<setprecision(2)<<p->next->data.price<<endl;
        p=p->next;   //更新p指针，指向下一个结点
    }
    return OK;
}

int main(int argc, const char * argv[]) 
{
    LinkList L;       		//定义一个LinkList类型的变量L
    InitList_L(L);              //初始化一个空的链表L
    Input_L(L);                 //输入链表数据
    Length_L(L);              	//求链表L的表长L->length
    AveRevise_L(L);            //计算所有图书的平均价格并修改价格
    Output_L(L);              	//输出链表L
    return 0;
}



