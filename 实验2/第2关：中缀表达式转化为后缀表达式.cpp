#include<iostream>
using namespace std;
#define  MAXSIZE  100
#define OK 1
#define ERROR 0
#define OVERFLOW -2
typedef int Status;
typedef struct
{
	char *base;
	char *top;
	int stacksize;
}SqStack;
Status InitStack(SqStack &S)
{//初始化栈
	S.base=new char[MAXSIZE];
	if(!S.base)
		return OVERFLOW;
	S.top=S.base;
	S.stacksize=MAXSIZE;
	return OK;
}
Status Push(SqStack &S, char e)
{//入栈
	if(S.top-S.base==S.stacksize)
	return ERROR;
	*S.top=e;
	S.top++;	
	return OK;
}

Status Pop(SqStack &S)
{//出栈
	if(S.top==S.base)
		return ERROR;
	S.top--;
	return OK;
}
char GetTop(SqStack S)
{//取栈顶元素
	if(S.top==S.base)
		return ERROR;
	return *(S.top-1);
}
char Precede(char a,char b)
{//比较运算符a和b的优先级
//    if((a=='('&&b==')')||(a=='='&&b=='='))
//		return '=';
//	else if(a=='('||a=='='||b=='('||(a=='+'||a=='-')&&(b=='*'||b=='/'))
//		return '<';
//	else
//		return '>';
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
void InfixToSuffix(SqStack OPTR,char s[])
{//将中缀表达式转化为后缀表达式并输出 
//		InitStack(OPTR);
//			Push(OPTR,'=');
		for(int i=0;s[i]!='\0';i++)
		{
			if('0'<=s[i]&&s[i]<='9')
				cout<<s[i];
			else
			{
				while(1)
				{
					if(Precede(GetTop(OPTR),s[i])=='<')
					{
						Push(OPTR,s[i]);
						break;
					}
					else if(Precede(GetTop(OPTR),s[i])=='>')
					{
						cout<<GetTop(OPTR);
						Pop(OPTR);
					}
					else
					{
						Pop(OPTR);
						break;
					}
				}
			}
		}
		cout<<endl;
}
int main()
{
	SqStack OPTR;
	InitStack(OPTR);      //初始化操作符栈OPTR
	Push(OPTR,'=');		//先在栈底放入'='便于以后比较符号优先级	
	char s[100];
	int i=1;
	while(cin>>s)
	{
		if(s[0]=='=')
			break;    	//当表达式只有一个“=”时，输入结束 
		else
			InfixToSuffix(OPTR,s); 	//将中缀表达式转化为后缀表达式并输出	

	}
//	cout<<i<<endl;
	return 0;
}

