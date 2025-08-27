#include <iostream>
#include<iomanip>
#include <string>
#define MAXSIZE 100
#define OK 1
#define ERROR 0
#define OVERFLOW -2
typedef int Status;
using namespace std;
typedef struct
{//操作数栈
	double* base;
	double* top;
	int  stacksize;
}SqStack;
Status InitStack(SqStack& S)
{//操作数栈初始化
	S.base=new double [MAXSIZE];
	if(!S.base)
		exit (OVERFLOW);
	S.top=S.base;
	S.stacksize=MAXSIZE; 
	return OK;
}
Status Push(SqStack& S, double e)
{//操作数栈入栈
	if(S.top-S.base==MAXSIZE)
		return ERROR;
	*S.top=e;//注意，入栈这里一定要写对，不然的话会一堆报错的！ 
	S.top++;
	return OK;
}
Status Pop(SqStack& S)
{//操作数栈出栈
	if(S.top==S.base)
		return ERROR;
	S.top--; 	
	return OK;
}
double GetTop(SqStack S)
{//操作数栈取栈顶元素
	if(S.base==S.top)
		return ERROR;	//若不存在栈顶元素则返回ERROR
	return *(S.top-1);
}
double Calculate(double a, char op, double b)
{//计算表达式“a op b”的值
	switch(op)
	{
	case '+':
    	return b+a;
//    	break;
	case '-':
		return b-a;
//		break;
	case '*':
		return b*a;
//		break;
	case '/':
		return b/a;
//		break;
	default:
		return ERROR;
	}
//	if(op=='+')
//    {
//    	return b+a;
//	}
//	else if(op=='-')
//	{
//		return b-a;
//	}
//	else if(op=='*')
//	{
//		return b*a;
//	}
//	else if(op=='/')
//	{
//		return b/a;
//	}
//	else
//		return ERROR;
}
double EvaluateExpression(SqStack OPND,char s[])
{//后缀算术表达式求值
 //设OPND为操作数栈
 //表达式求值算法调用Calculate函数 
		int i,x=0,e=0,flag=0;
		for(i=0;s[i]!='=';i++)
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
				if(flag==1)
				{
					double number=x;
					if(e!=0)
						number=number/e;
					Push(OPND,number);
					x=e=flag=0;
				}
				if(s[i]==' ')
					continue;
				double a=GetTop(OPND);
				Pop(OPND);
				double b=GetTop(OPND);
				Pop(OPND);
				double oper=s[i];
				Push(OPND,Calculate(a,oper,b));
			}
		}
		//cout<<fixed<<setprecision(2)<<GetTop(OPND)<<endl;
		//这里不需要再输出了，因为主函数中已经输出了！ 
		return GetTop(OPND);
}

int main()
{
	char s[100];
	//用字符数组存储表达式，每个数组元素仅存一个字符
	while(1)
	{
		cin.getline(s,100);		//输入一行含空格的后缀表达式
		if(s[0]=='=') 
			break;				//当表达式只有一个"="时，输入结束
		SqStack OPND;
		InitStack(OPND);		//初始化数字栈
		cout<<fixed<<setprecision(2)<<EvaluateExpression(OPND,s)<<fixed<<setprecision(2)<<endl;
	}
	return 0;
}
/*
1 2+8 2-7 4-/*=
1 2+=
1 2/=
=
*/



