#include <iostream>
#include <string.h>
#include<iomanip>
#define MAXSIZE 100
#define OK 1
#define ERROR 0
#define OVERFLOW -2
typedef int Status;
using namespace std;
typedef struct
{//运算符栈
    char *base;
	char *top;
	int stacksize;
}SqStack1;
Status InitStack1(SqStack1 &S)
{//运算符栈初始化
	S.base=new char [MAXSIZE];
	if(!S.base)
		exit(OVERFLOW);
	S.top=S.base;
	S.stacksize=MAXSIZE; 
	return OK;
}
Status Push1(SqStack1 &S, char e)
{//运算符栈入栈
	if(S.top-S.base==MAXSIZE)
	return ERROR;
	S.top++;
	*S.top=e;
	return OK;
}
Status Pop1(SqStack1 &S)
{//运算符栈出栈
	if(S.top==S.base)
	return ERROR;
	char e=*S.top;
	S.top--;
	return OK;
}
char GetTop1(SqStack1 S)
{//运算符栈取栈顶元素
	return *(S.top-1);
}
typedef struct
{//操作数栈
	double *base;
	double *top;
	int  stacksize;
}SqStack2;
Status InitStack2(SqStack2 &S)
{//操作数栈初始化
	S.base=new double [MAXSIZE];
	if(!S.base)
		exit(OVERFLOW);
	S.top=S.base;
	S.stacksize=MAXSIZE; 
	return OK;
}
Status Push2(SqStack2 &S,double e)
{//操作数栈入栈
	if(S.top-S.base==MAXSIZE)
	return ERROR;
	//S.top++;
	*S.top++=e;
	return OK;
}
Status Pop2(SqStack2 &S)
{//操作数栈出栈
	if(S.base==S.top)
		return ERROR;
//	double e=*S.top;
	S.top--;
	return OK;
}
double GetTop2(SqStack2 S)
{//操作数栈取栈顶元素
	return *(S.top-1);
}
double Calculate(double a,char op,double b)
{//计算表达式“a op b”的值
    if(op=='+')
    {
    	return b+a;
	}
	else if(op=='-')
	{
		return b-a;
	}
	else if(op=='*')
	{
		return b*a;
	}
	else if(op=='/')
	{
		return b/a;
	}
	else
		return 0;
}

char Precede(char a,char b)
{//比较运算符a和b的优先级
//	int i,j;
//	char pre[7][7]={// +   -   *   /   (   )   = 
//		             {'>','>','<','<','<','>','>'},  
//                     {'>','>','<','<','<','>','>'},  
//                     {'>','>','>','>','<','>','>'},  
//                     {'>','>','>','>','<','>','>'},  
//                     {'<','<','<','<','<','=','0'},  
//                     {'>','>','>','>','0','>','>'},  
//                     {'<','<','<','<','<','0','='}}; 
//                
//    switch(a)
//	{
//    	case '+': i=0; break;  
//        case '-': i=1; break;  
//        case '*': i=2; break;  
//        case '/': i=3; break;  
//        case '(': i=4; break;  
//        case ')': i=5; break;
//        case '=': i=6; break;
//	}
//    switch(b){
//    	case '+': j=0; break;  
//        case '-': j=1; break;  
//        case '*': j=2; break;  
//        case '/': j=3; break;  
//        case '(': j=4; break;  
//        case ')': j=5; break;
//        case '=': j=6; break;
//    }
//    return(pre[i][j]);
    if((a=='('&&b==')')||(a=='='&&b=='='))
		return '=';
	else if(a=='='||a=='('||b=='('||((a=='+'||a=='-')&&(b=='*'||b=='/')))
		return '<';
	else
		return '>';
}
Status In(char c){
    if(c=='+'||c=='-'||c=='*'||c=='/'||c=='#'||c=='('||c==')'||c=='['||c==']')
        return 1;
    else
        return 0;
}//In

double EvaluateExpression(SqStack1 OPTR,SqStack2 OPND,char s[])
{//算术表达式求值的算符优先算法
 //设OPTR和OPND分别为运算符栈和操作数栈
 //表达式求值算法调用Precede函数和Calculate函数 
//	InitStack1(OPTR);
//	Push1(OPTR,'#');
//	InitStack2(OPND);
//	char c;
//	char x;
//	double a,b; 
//	int i=0;
//	while(s[0]!='#'||GetTop1(OPTR)!='#'||s[0]!='=')
//	{
//		if(!In(s[i]))
//		{
//			cout<<"!"<<endl;
//			 a=(double)s[0];
//			Push2(OPND,a); //不是运算符，进入运算数栈。 
//			i++;
//			break;
//		}
//		else
//			switch(Precede(GetTop1(OPTR),s[i]))
//			{
//				case '<':
//					cout<<"<"<<endl;
//					Push1(OPTR,s[i]);
//					i++;
//					break;//栈顶元素优先级低 
//				case '=':
//						cout<<"="<<endl;
//					x=Pop1(OPTR);
//					i++;
//					break;//栈顶元素优先级低 
//				case '>':
//						cout<<">"<<endl;
//				x=GetTop1(OPTR);
//				Pop1(OPTR);
//                b=GetTop2(OPND);
//				Pop2(OPND);
//				a=GetTop2(OPND);
//				Pop2(OPND);
//				Push2(OPND,Calculate(a, x, b));
//				break;
//			}
//			i++;
//	}
		Push1(OPTR,'=');
		int i,x=0,e=0,flag=0;
		for(i=0;s[i]!='\0';i++)
		{
			if('0'<=s[i]&&s[i]<='9')
			{
				flag=1;
				x=x*10+(s[i]-'0');	
				if(e!=0)
					e=e*10;
			}
			else if(s[i]=='.')
				e=1;
			else		
			{
				if(flag!=0)
				{
					double number=x;	
					if(e!=0)
						number=number/e;
					Push2(OPND,number);		
					x=e=flag=0;
				}
				while(1)
				{
					if(Precede(GetTop1(OPTR),s[i])=='<')			
					{
						Push1(OPTR,s[i]);		
						break;
					}
					else if(Precede(GetTop1(OPTR),s[i])=='>')	
					{
						double a=GetTop2(OPND);
						Pop2(OPND);
						double b=GetTop2(OPND);
						Pop2(OPND);
						char oper=GetTop1(OPTR);
						Pop1(OPTR);
						Push2(OPND,Calculate(a,oper,b));
					}
					else
					{
						Pop1(OPTR);				
						break;
					}
				}
			}
		}
	return GetTop2(OPND);
}

int main()
{//设OPTR和OPND分别为运算符栈和操作数栈
	SqStack1 OPTR;
	InitStack1(OPTR);    //初始化OPND栈
	SqStack2 OPND;
	InitStack2(OPND);    //初始化OPTR栈
	Push1(OPTR,'=');     //提前在OPTR栈中放入'='，便于以后比较符号优先级        
    char s[100];
	while(cin>>s)
	{//循环读入多组数据	
		if(s[0]=='=') 
		   break;    //当表达式只有一个“=”时，输入结束 
		//输出中缀算术表达式的值
		cout<<fixed<<setprecision(2)<<EvaluateExpression(OPTR,OPND,s)<<endl;	
	}
//	cout<<Calculate(2,'+',2)<<endl;
//	cout<<Precede('+','*')<<endl;
	return 0;
}
/*#include<iostream>
using namespace std;
#define  MAX  100 
#define  OK	0
#define  ERROR -1
#define  OVERFLOW -2
typedef struct
{
	char *base;
	char *top;
	int stacksize;
}Stack1;
int InitStack1(Stack1 &S)
{
	S.base=new char[MAX];
	if(!S.base) return OVERFLOW;
	S.top=S.base;
	S.stacksize=MAX;
	return OK;
}
int push1(Stack1 &S, char e)  
{
	if(S.top-S.base==S.stacksize)
		return ERROR;
	*S.top=e;
	S.top++;
	return OK;
}
int pop1(Stack1 &S)  
{
	if(S.top==S.base)
		return ERROR;
	S.top--;
	return OK;
}
char top1(Stack1 S)  
{
	if(S.top==S.base)
		return ERROR;
  	return *(S.top-1);
}

typedef struct
{
	double *base;
	double *top;
	int  stacksize;
}Stack2;
int InitStack2(Stack2 &S)
{
	S.base=new double[MAX];
	if(!S.base) return OVERFLOW;
	S.top=S.base;
	S.stacksize=MAX;
	return OK;
}
int push2(Stack2 &S,double e)  
{
	if(S.top-S.base==S.stacksize)
        return ERROR; 	
	*S.top=e;
	S.top++;
	return OK;
}
int pop2(Stack2 &S)  
{
	if(S.top==S.base)
		return ERROR;
	S.top--;	
	return OK;
}
double top2(Stack2 S)  
{	
	if(S.top==S.base)
		return ERROR;
	return *(S.top-1);
}
double Fun(double a,double b,char op)
{
	if(op=='+')
		return b+a;
	else if(op=='-')
		return b-a;
	else if(op=='*')
		return b*a;
	else if(op=='/')
		return b/a;
}
char Precede(char a,char b)
{
	if((a=='('&&b==')')||(a=='='&&b=='='))
		return '=';
	else if(a=='('||a=='='||b=='('||(a=='+'||a=='-')&&(b=='*'||b=='/'))
		return '<';
	else
		return '>';
}
int main()
{
	char s[100];
	while(cin>>s&&s[0]!='=')
	{
		Stack1 op;
		InitStack1(op);	
		Stack2 data;
		InitStack2(data);
		push1(op,'=');
		int i,x=0,e=0,flag=0;
		for(i=0;s[i]!='\0';i++)
		{
			if('0'<=s[i]&&s[i]<='9')
			{
				flag=1;
				x=x*10+(s[i]-'0');	
				if(e!=0)
					e=e*10;
			}
			else if(s[i]=='.')
				e=1;
			else		
			{
				if(flag!=0)
				{
					double number=x;	
					if(e!=0)
						number=number/e;
					push2(data,number);		
					x=e=flag=0;
				}
				while(1)
				{
					if(Precede(top1(op),s[i])=='<')			
					{
						push1(op,s[i]);		
						break;
					}
					else if(Precede(top1(op),s[i])=='>')	
					{
						double a=top2(data);
						pop2(data);
						double b=top2(data);
						pop2(data);
						char oper=top1(op);
						pop1(op);
						push2(data,Fun(a,b,oper));
					}
					else
					{
						pop1(op);				
						break;
					}
				}
			}
		}
		printf("%.2f\n",top2(data));		
	}
	return 0;
}*/


