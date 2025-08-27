#include<iostream>
#include<iomanip>
#include<string>
#include <stdio.h>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -2
#define MAXSIZE 1000            
typedef struct
{
    string no;  	//编号
    string name;	//书名
    float price;	//价格
}Book;
typedef struct LNode
{
    int length;         //数据域（只计算头结点L的length值）
    Book data;          //数据域
    struct LNode *next; //指针域
}LNode,*LinkList;
/*int InitList_L(LinkList &L)          //注意引用&符号：形参变化，改变实参
{
    L=new LNode;
    L->next=NULL;
    return OK;
}
int Input_L(LinkList &L)             //注意引用&符号：形参变化，改变实参
{    
    LinkList p=L;                    //尾插法：p是链表的尾指针
    int n;
    cin>>n;                    
    while(n--)             	     //循环输入n本书的数据
    {
        LinkList q=new LNode;        //定义新指针q并分配地址    
        cin>>q->data.no>>q->data.name>>q->data.price;//数据
        q->next=NULL;                                 //指针
        p->next=q;                   //将新指针q插在尾指针p的后面
        p=q;                         //更新指针p，指向尾结点
    }
    return OK;                   
}                
int Max_L(LinkList L)                //求最大值
{
  LinkList p=L->next;
  int max=0;
  int num=0; 
  while(p)
  {
    if(p->next==NULL)
        max=p->data.price;//这块逻辑上就容易陷入死循环！因为每次进来都是p！p不变，就是一个无限次循环的东西！ 
        else{
    if(max<p->data.price)
            max=p->data.price;
        
    }
    p=p->next;
  }
  cout<<"1"<<endl;
    p=L->next;
    while(p)
    {
        if(p->data.price==max)
        num++;
        p=p->next;
    }
    cout<<num<<endl;
    p=L->next;
    cout<<"1"<<endl;
    while(p)
    {
       if(p->data.price==max)
        cout<<p->data.no<<" "<<p->data.name<<" "<<fixed<<setprecision(2)<<p->data.price<<endl;     
        p=p->next;            
    }
    return OK;
}
int main()
{
    LinkList L;                      //定义LinkList类型的指针L
    InitList_L(L);                   //创建:给指针L分配地址，初始化
    Input_L(L);                      //输入数据
    Max_L(L);                        //求最高价书,并输出相关信息
    return 0;                
}*/
/*void PrintList(LinkList L)
{//依次输出链表中的数据
    LinkList p = L->next;
    while (p)
    {
        if (p->next != NULL) cout << p->data << " ";
        else cout << p->data;
        p = p->next;
    }
    cout << endl;
}
void CreateList_R(LinkList& L, int n)
{//后插法创建单链表
    
}
void Decollate(LinkList &L, LinkList &L1)
{//奇偶链表的分割
}

int main()
{
	int n;
	while(cin>>n)
	{
		if(n==0) break;
		LinkList L=new LNode;
        CreateList_R(L,n);
        LinkList L1=new LNode;    //申请新链表L1
        L1->next=NULL;
        Decollate(L,L1);      //奇偶链表的分割
        PrintList(L1);
	}
	return 0;
}*/
/*int InitList_L(LinkList &L)              //注意引用&符号：形参变化，改变实参
{
    L=new LNode;
    L->next=NULL;
    return OK;
}
int Input_L(LinkList &L)            	//注意引用&符号：形参变化，改变实参
{    
    LinkList p=L;                  	//尾插法：p是链表的尾指针
    int n;
    cin>>n;                    
    while(n--)         	    		//循环输入n本书的数据
    {
        LinkList q=new LNode;        	//定义新指针q并分配地址    
        cin>>q->data.no>>q->data.name>>q->data.price;//数据
        q->next=NULL;                	//处理新结点s的指针
        p->next=q;                    	//将新指针q插在尾指针p的后面
        p=q;                        	//更新指针p，指向尾结点
    }
    return OK;                   
}
int Length_L(LinkList &L)       	//注意引用&符号：形参变化，改变实参
{    
    LinkList p=L;                 	//p指向链表的头结点
    L->length=0;                 	//链表的表长L->length初始化为0       
    while(p->next)                	//注意链表的头指针L不可改变,所以用p来操作
    {
        L->length++;              	//下一个结点存在，则链表的表长+1
        p=p->next;                	//更新指针p，指向下一个结点   
    }
    return OK;                             
}
int Locate_L(LinkList L)
{//查找最佳位置的图书并输出数据    
    int num;//查找次数
    cin>>num;
    int a[num];
    for(int i=0;i<num;i++)//每一个输入
        cin>>a[i];
    L->length=0;
    LinkList p=L->next;
        while(p)
        {
            L->length++;//这个length其实人家里面已经统计好了，是8！不需要你再写了！ 
            p=p->next;
        }
        p=L->next;
        cout<<L->length<<endl;
    for(int i=0;i<num;i++)//每一个输入
    {
        if(a[i]<=0||a[i]>L->length)
            cout<<"Sorry，the book on the best position doesn't exist!"<<endl;
        else
        {
            int n=1;
            p=L->next;
            while(p)
            { 
                if(a[i]==n)
                {   
                cout<<p->data.no<<" "<<p->data.name<<" "<<fixed<<setprecision(2)<<p->data.price<<endl;         
                } 
                n++;//注意逻辑，这个n++应该放在外面，否则永远a【i】 ！=n！ 
                p=p->next;
            }
        }
    }   
    return OK;
}
int main()
{
    LinkList L;                         //定义LinkList类型的指针L
    InitList_L(L);                   	//创建:给指针L分配地址，初始化
    Input_L(L);                        	//输入数据
    Length_L(L);						//计算链表长度 
	Locate_L(L);                    	//定位图书,并输出相关信息
    return 0;                
}*/
/*int InitList_L(LinkList &L)            	//注意引用&符号：形参变化，改变实参
{
    L=new LNode;
    L->next=NULL;
    return OK;
}
int Input_L(LinkList &L)            	//注意引用&符号：形参变化，改变实参
{    
    LinkList p=L;                    	//尾插法：p是链表的尾指针
    int n;
    cin>>n;                    
    while(n--)				//循环输入n本书的数据
    {
        LinkList q=new LNode;        	//定义新指针q并分配地址    
        cin>>q->data.no>>q->data.name>>q->data.price;//数据
        q->next=NULL;                	//处理新结点s的指针
        p->next=q;                    	//将新指针q插在尾指针p的后面
        p=q;                        	//更新指针p，指向尾结点
    }
    return OK;                   
}
int Length_L(LinkList &L)        	//注意引用&符号：形参变化，改变实参
{    
    LinkList p=L;                 	//p指向链表的头结点
    L->length=0;                  	//链表的表长L->length初始化为0       
    while(p->next)                	//注意链表的头指针L不可改变,所以用p来操作
    {
        L->length++;              	//下一个结点存在，则链表的表长+1
        p=p->next;                	//更新指针p，指向下一个结点  
    }
    return OK;                             
}
int Insert_L(LinkList &L)            	//注意引用&符号：形参变化，改变实参
{
     int pos;
    LinkList q=new LNode;
    cin>>pos;
    cin>>q->data.no>>q->data.name>>q->data.price;
    LinkList p=L->next;
    L->length=0;
    while(p)//统计长度
    {
        L->length++;
        p=p->next;
    }
    if(pos<=0||pos>L->length)
        cout<<"Sorry，the position to be inserted is invalid!"<<endl;
    else{
        p=L;
        int num=1;
        while(p)
        {
            if(pos==num)
            {
               q->next=p->next;
               p->next=q;
               cout<<"1"<<endl;
			   break; 
               
            }
            num++;
            p=p->next;
        }
        p=L->next;
        while(p)
        {
            cout<<p->data.no<<" "<<p->data.name<<" "<<fixed<<setprecision(2)<<p->data.price<<endl; 
            p=p->next;
        }
    }
    return OK;
}
int main()
{
    LinkList L;                         //定义LinkList类型的指针L
    InitList_L(L);                    	//创建:给指针L分配地址，初始化
    Input_L(L);                        	//输入数据
    Length_L(L);                    	//计算链表L的表长L->length
    Insert_L(L);                    	//给定位置插入,并输出相关信息
    return 0;                
}*/

int InitList_L(LinkList &L)               //注意引用&符号：形参变化，改变实参
{
    L=new LNode;
    L->next=NULL;
    return OK;
}
int Input_L(LinkList &L)                  //注意引用&符号：形参变化，改变实参
{    
    LinkList p=L;                         //尾插法：p是链表的尾指针
    int n;
    cin>>n;                    
    while(n--)                            //循环输入n本书的数据
    {
        LinkList q=new LNode;             //定义新指针q并分配地址    
        cin>>q->data.no>>q->data.name>>q->data.price;//数据
        q->next=NULL;                     //处理新结点s的指针
        p->next=q;                        //将新指针q插在尾指针p的后面
        p=q;                              //更新指针p，指向尾结点
    }
    return OK;                   
}
int Length_L(LinkList &L)            	//注意引用&符号：形参变化，改变实参
{    
    LinkList p=L;                     	//p指向链表的头结点
    L->length=0;                      	//链表的表长L->length初始化为0       
    while(p->next)                    	//注意链表的头指针L不可改变,所以用p来操作
    {
        L->length++;                  	//下一个结点存在，则链表的表长+1
        p=p->next;                    	//更新指针p，指向下一个结点  
    }
    return OK;                             
}
int Delete_same_L(LinkList &L)        	//注意引用&符号：形参变化，改变实参
{
    LinkList p=L->next;
   while(p)
   {
       LinkList q=p;
       while(q->next)
       {
           if(q->next->data.no==p->data.no)
            {
                LinkList s=q->next;
                q->next=q->next->next;
                delete s;
                L->length--;
            }
            q=q->next;
       }
       p=p->next;
   }
//    cout<<L->length<<endl;
//    p=L->next;
//    while(p)
//    {
//        cout<<p->data.no<<" "<<p->data.name<<" "<<fixed<<setprecision(2)<<p->data.price<<endl; 
//        p=p->next;
//    }
return OK;
}
int Output_L(LinkList L)  
{
    Length_L(L);  
    cout<<L->length<<endl;
    LinkList p=L;
    while(p->next)                	//用p存储链表L的头指针，即p指向链表的头结点
    {
        cout<<p->next->data.no<<" "<<p->next->data.name<<" "<<fixed<<setprecision(2)<<p->next->data.price<<endl;     
        p=p->next;    
    }
    return OK;
}
void add(int* a) 
{
	*a+=2;
}
int main()
{
//    LinkList L;                         //定义LinkList类型的指针L
//    InitList_L(L);                      //创建:给指针L分配地址，初始化
//    Input_L(L);                         //输入数据
//    Delete_same_L(L);                   //查重删除
//    Output_L(L);                        //输出结果
//    return 0; 
     
// int c=5;
//	  int *a=&c,b=3;  
//	  add(a);
//	  add(&b);
//	  cout<<*a<<" "<<b<<" "<<c<<endl; 
	int a=rand();
//	cout<<a<<endl;
	while(1){
		int b;
		cin>>b;
		if(a==b)
		{
			cout<<"correct!"<<endl;
			break;
		}
		else if(a<b)
		{
			cout<<"answer is smaller"<<endl;
		}
		else{
			cout<<"answer is bigger"<<endl;
		}
	}        
}
