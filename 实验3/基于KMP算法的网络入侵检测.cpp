#include "iostream"
#include "cstring"
#include<stdlib.h>
using namespace std;
#define MAXLEN 5000			//串的最大长度
typedef struct{   
   char *ch;			//存储串的一维数组
   int length;				//串的当前长度   
}HString;


void InputRule(HString ip[],int n)
{//输入n条规则，并将其中的n个ip地址存放到ip数组 
//	for(int i=0;i<n;i++)
//		{
//			ip[i].ch=new char[MAXLEN];	
//			char* a=new char [500];
//			//char *a=(char *)malloc(sizeof(char)*500);
//			cin.getline(a,500);
//			//int j=0;
//			int z=0;
//			//strcpy(ip[i].ch,a);
//			for(int j=0;a[j]!='\0';j++)
//			{
//				if('0'<=a[j]&&a[j]<='9')
//				{
//					ip[i].ch[z]=a[j];
//					z++;
//					ip[i].length=z;
//				}
//				else if(a[j]=='.'&&'0'<=a[j-1]&&a[j-1]<='9') 
//				{
//					ip[i].ch[z]=a[j];
//					z++;
//					ip[i].length++;
//				}
//				
//			}
//			ip[i].ch[z]='\0';
//		}
	for(int i=0;i<n;i++)
	{
		string ip1;
		ip[i].ch=new char [MAXLEN];
		getline(cin,ip1);
		int num=16,j;
		for(j=0;ip1[j]!=' ';j++)
		{
			ip[i].ch[j]=ip1[num++];
		}
		ip[i].length=j;
	}
}

void InputLog(HString &log,int m)
{//输入m条日志，并合并存放到log，返回log的length
	int j=0;
	for(int i=0;i<m;i++)
	{
		char *temp=new char [MAXLEN];
		cin.getline(temp,500);
		for(int k=0;k<strlen(temp);k++)
		{
			log.ch[j++]=temp[k];
		}
	}
	log.length=j;
}

void GetNext(HString pattern,int* next)
{//求模式串pattern的next函数值并存入数组next
//	next=new int [pattern.length];
//	int i=0,j=0;
//	next[0]=0;
//	while(i<pattern.length)
//	{
//		if(j==0||pattern.ch[i]==pattern.ch[j])
//		{
//			i++;
//			j++;
//			next[i]=j;
//		}
//		else
//			j=next[j];
//	}
   int j = 0, k = -1;
   next[0] = -1;
   while(j < pattern.length - 1)
   {
      if(k == -1 || pattern.ch[j] == pattern.ch[k])
      {
         j++;
         k++;
         next[j] = k;
      }
      else k = next[k];
   }
}
//	memset(next,0,sizeof(int)*(pattern.length));
//
//for(int i= 2, j = 0;i <= pattern.length; i++) 
//{
//     while (j&&pattern.ch[i - 1] !=  pattern.ch[j])
//	j = next[j - 1];
//	if (pattern.ch[j] == pattern.ch[i - 1])
//	++j;
//	next[i - 1] = j;
//  } 
//
//????
//????return?;


int Index_KMP(HString target,HString pattern,int* next)
{//KMP匹配算法,target为主串，pattern为子串。
//匹配成功返回主串中所含子串第一次出现的位置，否则返回-1。
//调用GetNext函数获取模式串的next数组
//	int i=0,j=0;
//	while(i<target.length&&j<pattern.length)
//	{
//		if(j==0||target.ch[i]==pattern.ch[j])
//		{
//			i++;
//			j++;
//		}
//		else
//		{
//			j=next[j];
//		}
//	}
//	if(j==pattern.length)
//		return 1;
//	else
//		return -1;
	next=new int [MAXLEN];
	int i = 0, j = 0;
   	GetNext(pattern, next);
   while(i < target.length && j < pattern.length)
   {
      if(j == -1||target.ch[i] == pattern.ch[j])
      {
         i++;
         j++;
      }
      else j = next[j];               //j回退。。。
   }
   if(j >= pattern.length)
       return (i - pattern.length);         //匹配成功，返回子串的位置
   else
      return (-1); 
}


int main()
{
	int n,m;
    cin>>n>>m;
    getchar();
    

    HString ip[5000];//ip数组存放n个ip地址 
    InputRule(ip,n);

    HString log;
	 log.ch=(char *)malloc(sizeof(char)*5000);
    strcpy(log.ch,"");
    log.length=0;
    InputLog(log,m);
    
    for(int i=0;i<n;i++)
    {
    	int *next=new int[ip[i].length];
        if(Index_KMP(log,ip[i],next)!= -1)
        {
            cout<<"Intrusion."<<endl;
            return 0;
        }
    }
    cout<<"No Intrusion."<<endl;
	
//	HString S,T;
//	S.ch=new char [MAXLEN];
//	T.ch=new char [MAXLEN];
//	cin>>S.ch>>T.ch;
////	cout<<S.ch<<endl;
////	cout<<T.ch<<endl;
//	S.length=strlen(S.ch);
//	T.length=strlen(T.ch);
//	int *next=new int [strlen(T.ch)];
//	int flag=Index_KMP(S,T,next);
//	//cout<<flag<<endl;
//	if(flag)
//		cout<<"founded it"<<endl;
//	else
//		cout<<"No found"<<endl;
    return 0;
}
