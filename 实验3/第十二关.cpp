#include "iostream"
#include<bits/stdc++.h>
#include <string>
#include<stdlib.h>
using namespace std;

#define MAXLEN 5000			//串的最大长度

struct Plant
{
	//植物信息定义 
	string name;										//植物名称 
	string sname;										//学名
	string place[100];									//分布地 
	string detail;										//详情描述 
};


typedef struct LNode
{
    Plant data;    	   //结点的数据域   
    struct LNode *next; //指针域
}LNode,*LinkList;

void ReadFile(LinkList &L,string filename)
{//读取文件，将数据存入链表
		ifstream is;
	if(!is)
		exit(0);
	is.open(filename.c_str());
	string line;
	string s;
	int flag=0;
	LinkList r=L;
	while(getline(is,line))
	{
		Plant temp;
		stringstream ss(line);
		string s;
		flag=0;
		while(getline(ss,s,'#'))
		{
			if(flag==0) temp.name=s;
			if(flag==1) temp.sname=s;
			if(flag==2) 
			{
				stringstream ssplace(s);
				string place;
				int placenum=0;
				while(getline(ssplace,place,'@'))
				{
					temp.place[placenum]=place;
					placenum++;
				}
			}
			if(flag==3) temp.detail=s;
			flag++;
		}
		LinkList q=new LNode;
		q->data=temp;
		q->next=NULL;
		r->next=q;
		r=q;
	}
	is.close();
}
int Is_EngChar(char c)
{//判断是否为英文字符，若是，则返回1，不是则返回0
    if((c>='0'&&c<='9')||(c>='a'&&c<='z'||(c>='A'&&c<='Z'))||c=='='||c=='!'||c=='?'||c=='_'||c=='{'||c=='}'||c==','|| c==';'||c=='-' || c=='/'||c=='('||c==')'|| c==':'||c=='×'||c=='['||c==']'||c=='.'|| c=='I')
        return 1;
    else
        return 0;
}

void GetNext(string pattern[], int next[],int newlength)
{//求模式串pattern的next函数值并存入数组next
//	int j=0, k=-1;
//   next[0] = -1;
//   while(j<pattern.length() - 1)
//   {
//      if(k == -1 || pattern[j] == pattern[k])
//      {
//         j++;
//         k++;
//         next[j] =k;
//      }
//      else k = next[k];
//   }
	for(int i=2,j=0;i<=newlength;i++)
	{
		while(j)
		{
			if(pattern[i]!=pattern[j+1])
				j=next[j];
		}
		if(pattern[j+1]==pattern[i])
			j++;
		next[i]=j;
	}
}

void GetChinese(string target,string ChiKey[],int *len)
{//将汉字存储在数组里,包括了汉字输入法下的标点
	for(int i=0;i<target.length();i++)
	{
		if(Is_EngChar(target[i]))
		{
			ChiKey[++*len]=target[i];
		}
		else
		{
			ChiKey[++*len]=target[i];
			ChiKey[*len]+=target[i+1];
			i++;
		}
	}
}

int Index_KMP(string target[], string pattern[], int next[],int len1,int len2)
{//KMP匹配算法,target为主串，pattern为子串
	//匹配成功返回主串中所含子串第一次出现的位置，否则返回-1
	//调用GetNext函数获取模式串的next数组
//	int i=0,j=0;
//	GetNext(pattern,next,len2);
//	while(i<len1&&j<len2)
//	{
//		if(j==-1||target[i]==pattern[j])
//		{
//			i++;
//			j++;
//		}
//		else
//			j=next[j];
//	}
//	if(j>=len2)
//		return target.length()-j-1;
//	else
//		return -1;
//	for(int i=1;j=0)
	for(int i=1,j=0;i<=len1;i++)
	{
		while(j>0)
		{
			if(pattern[j+1]!=target[i])
			{
				j=next[j];
			}
		}
		if(pattern[j+1]==target[i])
			j++;
		if(j==len2)
		return i-len2+1;
	}
	return -1;
}

void SearchInfo(LinkList L,string keyword)
{//调用调用Index_KMP函数进行关键信息查询
//	int next[6000];
//	LinkList r=L;
//	int i=0;int j=1;
//	while(r)
//	{
//		GetChinese(r->data.detail,string ChiKey[],int *len);
//		string chine[];
//	int i=Index_KMP(r->data.detail,keyword,next,i,j);
//		if(i!=0)
//		{
//			cout<<r->data.name<<endl;
//		}
//		r=r->next;
//	}
	LinkList p=L->next;
	while(p)
	{
	int l1=0,l2=0,*len1,*len2,next[MAXLEN];
	len1=&l1;len2=&l2;
	string pattern[5000];
	string target[5000];
	GetChinese(keyword,pattern,len2);
	GetChinese(p->data.detail,target,len1);
	int f=Index_KMP(target,pattern,next,11,12);
	if(f!=-1)
	cout<<p->data.name<<endl;
	p=p->next;
}
}


void InitList(LinkList &L)
{//构造一个空的单链表L
    L=new LNode;
    L->next=NULL;
}

int main()
{
	string keyword;
	cin >> keyword;
	LinkList L;
	InitList(L);
	string filename="plant.txt";
	ReadFile(L,filename); 
	int num = keyword.length();
	SearchInfo(L,keyword);
	return 0;
}


