#include<iostream>
#include<string>
#include "cstring"
#include<bits/stdc++.h>
using namespace std;

#define ASCII_SIZE 256     //ASCII码共256位，可表示所有字符，作为坏字符数组的大小
#define MAXLEN 5000			//串的最大长度
typedef struct{   
   char *ch;				   //存储串的一维数组
   int length;				   //串的当前长度   
}HString;

void InputRule(HString ip[],int n)
{//将输入的n个ip地址存放到ip数组
   for(int i=0;i<n;i++)
   {
   		ip[i].ch=new char [MAXLEN];
   		char s[MAXLEN];
   		cin.getline(s,MAXLEN);
   		for(int j=0;j<strlen(s);j++)
   		{
   			if(s[j]=='i'&&s[j+1]=='p'&&s[j+2]==':')
			{
			   	int m;
			   	for(m=0;s[m+j+3]!=' ';m++)
			   	{
			   		ip[i].ch[m]=s[m+j+3];	
				}
				ip[i].length=m;
				break;
			}	
		}
	}
}

void InputLog(HString &log,int m)
{//将输入的m条日志合并存放到log，返回log的总长度
   	log.length=0;
   	log.ch=new char [MAXLEN];
   	for(int i=0;i<m;i++)
   	{
   		char s[MAXLEN];
		  cin.getline(s,MAXLEN);
		  strcat(log.ch,s);
		  log.length+=strlen(s);	
	}
}

void getBC(HString pattern,int *bc)
{//得到坏字符bc数组
   if(!bc) bc=new int[ASCII_SIZE];
	for(int i=0;i<ASCII_SIZE;i++)
	{
	   bc[i]=-1;
	}
	for(int i=0;i<pattern.length;i++)
	{
	   bc[pattern.ch[i]]=i;
	}
}

void getGS(HString pattern,int *suffix,bool *prefix)
{//得到好后缀gs，其中suffix为int类型数组存储后缀字符对应前面的位置，prefix为bool类型数组存储是否存在匹配的前缀字符串
//suffix和prefix共同构成好后缀数组
	int n=pattern.length;
	for(int i=0;i<n-1;i++)
	{
	   suffix[i]=-1;
	   prefix[i]=0;
	}
	for(int i=0;i<n-1;i++)
	{
	   int j=i;
	   int k=0;
	   while(j>=0&&pattern.ch[j]==pattern.ch[n-1-k])
	   {
	      j--;
	      k++;
	      suffix[k]=j+1;
	   }
	   if(j==-1)
	   prefix[k]=1;
	}
}

int getGSMove(int *suffix,bool *prefix,int bc_pos,int pattern_length)
{//利用suffix和prefix数组，返回好后缀移动的次数
//bc_pos表示坏字符BC的位置（后一位为好后缀起点位置）
	int l=pattern_length-1-bc_pos;
	if(suffix[l]!=-1)
	return bc_pos+1-suffix[l];
	for(int i=bc_pos+2;i<pattern_length;i++)
	{
	   if(prefix[pattern_length-i])
	   return i;
	}
	return 0;
}

int Index_BM(HString str,HString pattern)
{//在str.ch中匹配pattern.ch，匹配成功返回主串中所含子串第一次出现的位置，否则返回-1。
//分别求坏字符数组bc和好字符数组suffix、prefix，分别计算两个策略的移动位数，取大值作为最终移动位数
	int n=str.length;
	int m=pattern.length;
	int bc[ASCII_SIZE];
	int *suffix;
	bool *prefix;
	suffix=new int[m];
	prefix=new bool[m];
	getBC(pattern,bc);
	getGS(pattern,suffix,prefix);
	int i=0;
	while(i<=n-m)
	{
	   int j=0;
	   for(j=m-1;j>=0;j--)
	   {
	      if(pattern.ch[j]!=str.ch[i+j])
	      break;
	   }
	   if(j<0)
	   {
	      delete suffix;
	      delete prefix;
	      return i;
	   }
	   else
	   {
	      int numbc=j-bc[str.ch[i+j]];
	      int numgs=0;
	      if(j<m-1)
	      {
	         numgs=getGSMove(suffix,prefix,m,j);
	      }
	      i+=numbc>numgs?numbc:numgs;
	   }
	}
	delete suffix;
	delete prefix;
	return -1;
}



int main()
{
	 int n,m;
    cin>>n>>m;
    getchar();
    HString ip[5000];	//ip数组存放n个ip地址 
    InputRule(ip,n);	   //输入n行规则，从规则中找到所有的ip地址，保存至ip数组中

    HString log;
	 log.ch=(char *)malloc(sizeof(char)*5000);
    strcpy(log.ch,"");	//将log.ch初始化为空字符串
    log.length=0;
    InputLog(log,m);	//输入m行日志，将m行日志合并为1个长日志并保存至log中，返回长日志log的长度
    
    for(int i=0;i<n;i++)
    {
        if(Index_BM(log,ip[i])!=-1)		//返回值不为-1则匹配成功
        {
            cout<<"Intrusion."<<endl;
            return 0;
        }
    }
    cout<<"No Intrusion."<<endl;
    return 0;

}
