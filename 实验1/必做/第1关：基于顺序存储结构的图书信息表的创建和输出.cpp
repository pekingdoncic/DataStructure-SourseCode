#include<iostream>
#include<string>
#include<string.h>        
#include<iomanip>
using namespace std;
#define OK 1 
#define ERROR 0
#define OVERFLOW -2
#define MAXSIZE 1000    
typedef struct        
{
    char no[20];                
    char name[50];
    float price;
}Book;
typedef struct        
{                        
    Book *elem;                   //Book类型的数组指针elem            
    int length;                   //顺序表的表长            
}SqList;            
int InitList_Sq(SqList &L)        //注意引用&,形参变化改变形参        
{                                
    L.elem=new Book[MAXSIZE];     //动态分配存储空间        
    if(!L.elem)exit(OVERFLOW);    //分配空间失败，则程序结束                    
    L.length=0;        
    return OK;            
}
int Input_Sq(SqList &L)            //引用&的作用：形参变化改变形参
{
     SqList s;//这么做不行！ 
	s.elem=new Book;
	for(int i=0;i<MAXSIZE;i++)//注意，这块不能写length！因为初始化的时候为0！ 
    {
        cin>>s.elem->no>>s.elem->name>>s.elem->price;
        if(strcmp(s.elem->no,0)==0&&strcmp(s.elem->name,0)==0&&s.elem->price==0)
            break;
           // L.elem[i]=s.elem;
         //  L.elem[i].name=s.elem.name;
       strcpy(L.elem[i].name,s.elem->name);
       strcpy(L.elem[i].no,s.elem->no);
       L.elem[i].price=s.elem->price; 
//	L.elem[i]=s.elem;
       L.length++;
    }
//    for(int i=0;i<MAXSIZE;i++)//注意，这块不能写length！因为初始化的时候为0！ 
//    {
//    	Book c;
//        cin>>c.no>>c.name>>c.price;
//        if(strcmp(c.no,"0")==0&&strcmp(c.name,"0")==0&&c.price==0)
//            break;
//        else
//		{
//	       strcpy(L.elem[i].no,c.no);
//	       strcpy(L.elem[i].name,c.name);
//	       L.elem[i].price=c.price;
//	       L.length++;
//   		}
//    }
    return OK;
}

//     for (int i=0;i<MAXSIZE;i++)        
//    {
//        cin>>L.elem[i].no>>L.elem[i].name>>L.elem[i].price;    
//        if(strcmp(L.elem[i].no,"0")&&strcmp(L.elem[i].name,"0")&&L.elem[i].price==0)        
//            return OK;            //非法输入则函数结束
//        else 
//            L.length++;           //合法输入，表长才+1
//    }
//    return OK;

int Output_Sq(SqList L)    
{
    cout<<L.length<<endl;
    for(int i=0;i<L.length;i++)
        cout<<L.elem[i].no<<" "<< L.elem[i].name<<" "<<fixed<<setprecision(2)<<L.elem[i].price<<endl;
    return OK;
}
int main()
{
    SqList L;                   //定义一个SqList的顺序表L
    InitList_Sq(L);             //创建：分配空间，初始化
    Input_Sq(L);                //输入数据
    Output_Sq(L);               //输出数据
    return 0;
}
