#include <iostream>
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
		if(S.top-S.base==S.stacksize)
	return ERROR;
	*S.top=e;
	S.top++;
	return OK;
}

Status Pop1(SqStack1 &S)
{//运算符栈出栈
	if(S.base==S.top)
	return ERROR;
	S.top--;
	return OK;
}
char GetTop1(SqStack1 S)
{//运算符栈取栈顶元素
	if(S.top==S.base)
		return ERROR;
	else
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
		S.base=new double[MAXSIZE];
	if(!S.base) return OVERFLOW;
	S.top=S.base;
	S.stacksize=MAXSIZE;
	return OK;
}
Status Push2(SqStack2 &S,double e)
{//操作数栈入栈
	if(S.top-S.base==S.stacksize)
	return ERROR;
	*S.top=e;
	S.top++;
	return OK;
}
Status Pop2(SqStack2 &S)
{//操作数栈出栈
	if(S.top==S.base)
	return ERROR;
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
    	return b+a;
    else if(op=='-')
    	return b-a;
    else if(op=='*')
    	return b*a;
    else if(op=='/')
    	return b/a;
    else
		return ERROR;
}

char Precede(char a,char b)
{//比较运算符a和b的优先级
    	int i,j;
        char p[7][7]={  // +   -   *   /   (   )   = 
		             {'>','>','<','<','<','>','>'},  
                     {'>','>','<','<','<','>','>'},  
                     {'>','>','>','>','<','>','>'},  
                     {'>','>','>','>','<','>','>'},  
                     {'<','<','<','<','<','=','0'},  
                     {'>','>','>','>','0','>','>'},  
                     {'<','<','<','<','<','0','='}
					 }; 
                
    switch(a)
	{
    	case '+': i=0; break;  
        case '-': i=1; break;  
        case '*': i=2; break;  
        case '/': i=3; break;  
        case '(': i=4; break;  
        case ')': i=5; break;
        case '=': i=6; break;
	}
    switch(b){
    	case '+': j=0; break;  
        case '-': j=1; break;  
        case '*': j=2; break;  
        case '/': j=3; break;  
        case '(': j=4; break;  
        case ')': j=5; break;
        case '=': j=6; break;
    }
    return(p[i][j]);
}
Status In(char c){
    if(c=='+'||c=='-'||c=='*'||c=='/'||c=='#'||c=='('||c==')'||c=='['||c==']')
        return 1;
    else
        return 0;
}//In


//double EvaluateExpression(SqStack1 OPTR,SqStack2 OPND,char s[])
//{//算术表达式求值的算符优先算法
// //设OPTR和OPND分别为运算符栈和操作数栈
// //表达式求值算法调用Precede函数和Calculate函数   ???
//   int i,flag=0;
//		double x=0,e=0;
//		for(i=0;s[i]!='\0';i++)
//		{
//			if('0'<=s[i]&&s[i]<='9')//x是为了保存多位正整数！ 
//			{
//				flag=1;//显示是否有数字！ 
//				cout<<"x:"<<x<<endl;
//				x=x*10+(s[i]-'0');
//				cout<<"x: "<<x<<endl;	
//				if(e!=0)//e是控制小数的，防止这样计数导致数字扩大10倍！ 
//					e=e*10;
//			}
//			else if(s[i]=='.')
//				e=1;
//			else		
//			{
//				if(flag!=0)
//				{
//					double number=x;	
//					if(e!=0)
//						number=number/e;
//					Push2(OPND,number);		
//					x=e=flag=0;
//				}
//				while(1)
//				{
//					if(Precede(GetTop1(OPTR),s[i])=='<')//小于就存入栈			
//					{
//						Push1(OPTR,s[i]);		
//						break;
//					}
//					else if(Precede(GetTop1(OPTR),s[i])=='>')//大于就拿出来运算！ 
//					{
//						double a=GetTop2(OPND);
//						Pop2(OPND);
//						double b=GetTop2(OPND);
//						Pop2(OPND);
//						char oper=GetTop1(OPTR);
//						Pop1(OPTR);
//						Push2(OPND,Calculate(a,oper,b));
//					}
//					else//其他情况就出 
//					{
//						Pop1(OPTR);				
//						break;
//					}
//				}
//			}
//		}
//		return GetTop2(OPND);
//}
double  EvaluateExpression(SqStack1 OPTR,SqStack2 OPND,char s[]){
	int flag=0,e=0;
	double x=0;
	for(int i=0;s[i]!='\0';i++)
	{
		if(s[i]>='0'&&s[i]<='9')//是数字
		{
			x=x*10+(s[i]-'0');
			e=1;
		}
		else if(s[i]=='.'){
			e*=10;
		}
		else{
			
		} 
	}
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
	return 0;
}

/*#include <iostream>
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
//	S.top++;
	*S.top=e;
	S.top++;
	return OK;
}
Status Pop1(SqStack1 &S)
{//运算符栈出栈
	if(S.top==S.base)
	return ERROR;
//	char e=*S.top;
	S.top--;
	return OK;
}
char GetTop1(SqStack1 S)
{//运算符栈取栈顶元素
	if(S.top==S.base)
		return ERROR;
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
	*S.top=e;
	S.top++;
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
		return ERROR;
}

char Precede(char a,char b)
{//比较运算符a和b的优先级
	int i,j;
	char p[7][7]={  // +   -   *   /   (   )   = 
		             {'>','>','<','<','<','>','>'},  
                     {'>','>','<','<','<','>','>'},  
                     {'>','>','>','>','<','>','>'},  
                     {'>','>','>','>','<','>','>'},  
                     {'<','<','<','<','<','=','0'},  
                     {'>','>','>','>','0','>','>'},  
                     {'<','<','<','<','<','0','='}
					 }; 
                
    switch(a)
	{
    	case '+': i=0; break;  
        case '-': i=1; break;  
        case '*': i=2; break;  
        case '/': i=3; break;  
        case '(': i=4; break;  
        case ')': i=5; break;
        case '=': i=6; break;
	}
    switch(b){
    	case '+': j=0; break;  
        case '-': j=1; break;  
        case '*': j=2; break;  
        case '/': j=3; break;  
        case '(': j=4; break;  
        case ')': j=5; break;
        case '=': j=6; break;
    }
    return(p[i][j]);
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
	//Push1(OPTR,'#');
/*	int i=0,d=0,flag=0;	
	double a,b,x=0.0;
	char c;
	while(s[i]!='\0'||GetTop1(OPTR)!='\0')
	{
		if(!In(s[i]))
		{
			double x=0.0;
			if('0'<=s[i]&&s[i]<='9')
			{
				flag=1;
				x=x*10+(s[i]-'0');
				if(d!=0)
					d*=10;
			}
			else if (s[i]=='.')
				d=1;
//			double dec=0.0,point=1.0;
//			while(s[i]>='0'&&s[i]<='9')
//            {
//					point*=0.1;
//				dec+=(s[i++]-48)*point;
//			}
//			x+=dec;
//			Push2(OPND,x);
//			i++;
//			cout<<i<<endl;
			}
	else
		{	
//			Push1(OPTR,s[i]);
//			c=GetTop1(OPTR);
//			cout<<c<<endl;
		//	cout<<Precede(GetTop1(OPTR),s[i])<<endl;
			if(flag!=0)
			{
				double num=x;
				if(d!=0)
					num=num/d;
				Push2(OPND,num);
				x=d=flag=0;
			}
			while(1)
			{		
			switch(Precede(GetTop1(OPTR),s[i]))
			{
				case '<':
					Push1(OPTR,s[i]);
					i++;
					break;
				case '>':
					c=GetTop1(OPTR);
					Pop1(OPTR);
					b=GetTop2(OPND);
					Pop2(OPND);
					a=GetTop2(OPND);
					Pop2(OPND);
					Push2(OPND,Calculate(a,c,b));
					break;
				case '=':
					c=GetTop1(OPTR);
					Pop1(OPTR);
					i++;
					break;	
			}	
		}		
	} 
	return GetTop2(OPND);	
}*/
//	int i,x=0,a=0,flag=0;
//  	for(i=0;s[i]!='\0';i++)
// 	{
//   	if('0'<=s[i]&&s[i]<='9')
//     {
//		 flag=1;
//		 x=x*10+(s[i]-'0'); 
//		 if(a!=0)
//		 a=a*10;
//	 }
// 	else if(s[i]=='.')
// 		a=1;
//	 else 
//	 {
//	 if(flag!=0)
//	 {
//		double num=x;	
//		if(a!=0)
//		num=num/a;
//		Push2(OPND,num);	
//		x=a=flag=0;
//		}
//		while(1)
//		{
//		if(Precede(GetTop1(OPTR),s[i])=='<')	
//		{
//		Push1(OPTR,s[i]);	
//		break;
//		}
//		else if(Precede(GetTop1(OPTR),s[i])=='>')	
//		{
//		double a=GetTop2(OPND);
//		Pop2(OPND);
//		double b=GetTop2(OPND);
//		Pop2(OPND);
//		char oper=GetTop1(OPTR);
//		Pop1(OPTR);
//		Push2(OPND,Calculate(a,oper,b));
//		}
//		else
//		{
//		Pop1(OPTR);	
//		break;
//		}
//		}
//		}
//		}
//	return GetTop2(OPND);

//}
/*double EvaluateExpression(SqStack1 OPTR,SqStack2 OPND,char s[])
{//算术表达式求值的算符优先算法
 //设OPTR和OPND分别为运算符栈和操作数栈
 //表达式求值算法调用Precede函数和Calculate函数?
 int i=0;
 char theta;
 double a,b;
 InitStack1(OPTR);
 InitStack2(OPND);
 Push1(OPTR,'=');
 while (s[i]!='='||GetTop1(OPTR)!='=')
 {
 	if (!In(s[i]))
  {
 double num=0.0;
 while (s[i]!='.'&&s[i]>='0'&&s[i]<='9')
 num=s[i++]-48+10*num;
 if (s[i]=='.') i++;
 double dec=0.0,point=1.0;
 while (s[i]>='0'&&s[i]<='9')
 {
 point*=0.1;
 dec+=(s[i++]-48)*point;
 }
 num+=dec;
 Push2(OPND,num);
 }
 else
 switch (Precede(GetTop1(OPTR),s[i]))
 {
 case '<':
 Push1(OPTR,s[i++]);
 break;
 case '>':
 theta=GetTop1(OPTR);
 Pop1(OPTR);
 b=GetTop2(OPND);
 Pop2(OPND);
 a=GetTop2(OPND);
 Pop2(OPND);
 Push2(OPND, Calculate(a,theta,b));
 break;
 case '=':
 Pop1(OPTR);
 i++;
 break;
 default:
 break;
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
	return 0;
}*/
//	if(!In(s[i]))
//	{
//	double num=0.0;
//	while (s[i]!='.'&&s[i]>='0'&&s[i]<='9')
//		num=s[i++]-48+10*num;
//	if (s[i]=='.') 
//		i++;
//	double dec=0.0,point=1.0;
//	while (s[i]>='0'&&s[i]<='9')
//	{
//		point*=0.1;
//		dec+=(s[i++]-48)*point;
//	}
//	num+=dec;
//	Push2(OPND,num);
//	}
// 	int?i=0;
// ????char?theta;
// ????double?a,b;
// ????InitStack1(OPTR);
// ????InitStack2(OPND);
// ????Push1(OPTR,'=');
// ????while?(s[i]!='='||GetTop1(OPTR)!='=')
// ????{
// ????????if?(!In(s[i]))
// ????????{
// ????????????double?num=0.0;
// ????????????while?(s[i]!='.'&&s[i]>='0'&&s[i]<='9')
// ????????????????num=s[i++]-48+10*num;
// ????????????if?(s[i]=='.')?i++;
// ????????????double?dec=0.0,point=1.0;
// ????????????while?(s[i]>='0'&&s[i]<='9')
// ????????????{
// ????????????????point*=0.1;
// ????????????????dec+=(s[i++]-48)*point;
// ????????????}
// ????????????num+=dec;
// ????????????Push2(OPND,num);
// ????????}
// ????????else
// ???????????switch?(Precede(GetTop1(OPTR),s[i]))
// ????????????{
// ????????????????case?'<':
// ????????????????????Push1(OPTR,s[i++]);
// ????????????????????break;
// ????????????????case?'>':
// ????????????????????theta=GetTop1(OPTR);
// ????????????????????Pop1(OPTR);
// ????????????????????b=GetTop2(OPND);
// ????????????????????Pop2(OPND);
// ????????????????????a=GetTop2(OPND);
// ????????????????????Pop2(OPND);
// ????????????????????Push2(OPND,?Calculate(a,theta,b));
// ????????????????????break;
// ????????????????case?'=':
// ????????????????????Pop1(OPTR);
// ????????????????????i++;
// ????????????????????break;
// ????????????????default:
// ????????????????????break;
// ????????????}
// ????}
// ????return?GetTop2(OPND);
