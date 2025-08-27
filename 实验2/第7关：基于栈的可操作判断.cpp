#include <iostream>
#define MAXSIZE 100
#define OK 1
#define ERROR 0
#define OVERFLOW -2
typedef int Status;
using namespace std;
typedef struct
{
    char* base;
    char* top;
    int stacksize;
}SqStack;
Status InitStack(SqStack& S)
{//初始化栈
   S.base=new char [MAXSIZE];
   if(!S.base)
   	exit(OVERFLOW);
   S.top=S.base;
   S.stacksize=MAXSIZE;
    return OK;
}
Status Push(SqStack& S)
{//入栈
  if(S.top-S.base==MAXSIZE)
  	return	OVERFLOW;
  else
  	S.top++;
	return OK;
}
Status Pop(SqStack& S)
{//出栈
  	if(S.top==S.base)
  		return ERROR;
  	else
  		S.top--;
    return OK;
}
Status IsEmpty(SqStack S)
{//判断栈是否为空，空返回1，否则返回0
    if(S.top==S.base)
    	return OK;
    else
    	return ERROR;
}
//bool Judge(char a[], SqStack& S)
//{//栈的可操作判断
//	int i=0;
//	int flag=1;
//	while(a[i]!='\0')
//	{
//		if(a[i]=='I')
//			Push(S);
//		else
//			{
//				if(IsEmpty(S)==1)
//				{
//
//					flag=0;
//					break;
//				}
//				Pop(S);
//			}
//			i++;
//	}
//	if(IsEmpty(S)!=1)
//		flag=0;
//    if(flag==1)
//    	return true;
//    else
//    	return false;
//}
bool Judge(char a[], SqStack& S){
	int i=0;
	//bool flag=true;
	while(a[i]!='\0'){
		if(a[i]=='I'){
			Push(S);
		}
		else{
			if(IsEmpty(S)==1){
			//	cout<<"1"<<endl; 
//				flag=false;
				return false;
			}	
			else
				Pop(S);
		}
		i++;
	}
	return true;//注意，最外面需要加上return TRUE,否则就这个函数默认返回false 
	//return flag;
}
int main()
{
    char a[100];
    while(cin>>a)
    {
        if(a[0]=='0') break;
        SqStack op;
        InitStack(op);
        //cout<<Judge(a,op)<<endl;
        if(Judge(a,op)) 
		cout<<"TRUE"<<endl;
        else cout<<"FALSE"<<endl;
    }
    return 0;
}
