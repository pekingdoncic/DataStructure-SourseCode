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
{//栈初始化
	S.base=new char [MAXSIZE];
	if(!S.base) 
		return OVERFLOW;
	S.top=S.base;
	S.stacksize=MAXSIZE;
	return OK;
}
Status Push(SqStack& S, char e)
{//入栈
	if(S.top-S.base==MAXSIZE)
		return OVERFLOW;
	else
		*S.top=e;
		S.top++;
	return OK;
}
Status Pop(SqStack& S)
{//出栈返回栈顶元素
	if(S.top==S.base)
		return ERROR;
	else
		S.top--;
}
//Status IsPalindrome(SqStack& S, char* t)
//{//判断栈的回文字符序列，不等则返回零, 相等则返回1
//	int num=0;
//	while(t[num]!='\0')//计数 
//	{
//		num++;
//	}
////	num++;
//	//cout<<num<<endl; 
//	int mod=num%2;
//	int k;
//	if(mod==1)
//		k=num/2+1;
//	else
//		k=num/2;
//	for(int i=0;i<k;i++)
//	{
//		Push(S,t[i]);	
//	} 
//	int flag=1;
//	for(int i=0;i<k;i++)
//	{
//		//cout<<"1"<<endl; 
//		char e=t[num-1-i];
//		Pop(S);
//		//cout<<"e: "<<e<<endl;
//		if(e!=t[i])
//		{
//			flag=0;
//			break;
//		}
//	}
//	return flag;
//}
Status IsPalindrome(SqStack& S, char* t){
	int length=0;
	while(t[length]!='\0')//字符空白是\0，不是0！ 
	{
		length++;
	}
	cout<<length<<endl;
	int k,i;
	if(length%2==1){
		k=length/2+1;
	}
	else{
		k=length/2;
	}
	for(i=0;i<k;i++){
		Push(S,t[i]);
	}
	cout<<"i: "<<i<<endl;
	while(t[i]!='\0'){
		if(t[i]!=t[length-i-1]){
			cout<<"i: "<<i<<endl;
			return ERROR;
		}
		i++;
	}
	return OK;
}
int main()
{
  	char t[100];
	while(cin>>t&&t[0]!='0')
	{
		SqStack S;
		InitStack(S);
		if(IsPalindrome(S,t)==1) cout<<"YES"<<endl;
		else cout<<"NO"<<endl;
	}
	return 0;
}
