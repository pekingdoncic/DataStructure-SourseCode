/*#include "iostream"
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
int Is_EngChar(char c) {
	//判断是否为英文字符，若是，则返回1，不是则返回0
	if ((c >= '0' && c <= '9') || ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) || c == '=' || c == '!' || c == '?' || c == '_' || c == '{' || c == '}' || c == ',' || c == ';' || c == '-' || c == '/' || c == '(' || c == ')' || c == ':' || c == '×' || c == '[' || c == ']' || c == '.' || c == 'I')
		return 1;

	else
		return 0;
}

void GetNext(string pattern[], int next[],int newlength)
{//求模式串pattern的next函数值并存入数组next
//	for (int i = 1, j = 0; i<newlength; i++) 
//	{
//		while (j && pattern[i] != pattern[j])
//		{
//			if(pattern[i] != pattern[j])
//				j = next[j];
//		}	
//		if (pattern[j] == pattern[i])
//			++j;
//		next[i] = j;
//	}
//	int i=1;
//	int j;
//	next[1]=0;
//	while(i<newlength)
//	{
//		if(j==0||pattern[i]==pattern[j])
//		{
//			i++;j++;
//			next[i]=j;
//		}
//		else
//			j=next[j];
//	}
	int i=0; 
	next[0]=-1;
	int j=-1;
	while(i<newlength-1)
	{
		if(j==-1||pattern[i]==pattern[j])
		{
			i++;
			j++;
			next[i]=j;	
		}
		else
			j=next[j];		
	}
}

void GetChinese(string target,string ChiKey[],int *len)
{//将汉字存储在数组里,包括了汉字输入法下的标点
//	for (int i = 0; i < target.length(); i++) 
//	{
//		if (Is_EngChar(target[i])==1) 
//		{
//			(*len)++;
//			ChiKey[*len] = target[i];
//		} 
//		else 
//		{
//				(*len)++;
//			ChiKey[*len] = target[i];
//				i++;
//			ChiKey[*len]+=target[i];
//		}
//	}
//	int j=0;
	for(int i=0;i<target.length();i++)
	{
		char c=target.at(i);
		if(Is_EngChar(c)==1)
		ChiKey[(*len)++]=c;
		else
		{
		ChiKey[(*len)++]=target.substr(i,3);
		i+=2;
		}
	}
//	*len=j;
}

int Index_KMP(string target[], string pattern[], int next[],int len1,int len2)
{//KMP匹配算法,target为主串，pattern为子串
	//匹配成功返回主串中所含子串第一次出现的位置，否则返回-1
	//调用GetNext函数获取模式串的next数组
//	for (int i = 1, j = 0; i <len1; i++) 
//	{
//		while (j > 0 && pattern[j+1]!=target[i])
//			j = next[j];
//		if (pattern[j + 1]==target[i])
//			j++;
//		if (j == len2) 
//		{
//			return i - len2 + 1;
//		}
//	}
//	return -1;
	int i=0,j=0;
	GetNext(pattern,next,len2);
	while(i<len1&&j<len2)
	{
		if(j==-1||target[i]==pattern[j])
		{
			i++;
			j++;
		}
		else
		{
			j=next[j];
		}
	}
	if(j==len2)
		return i-j;
	else
		return -1;
}

void SearchInfo(LinkList L,string keyword)
{//调用调用Index_KMP函数进行关键信息查询
//	LinkList r=L;
//	while (r->next) 
//	{
//		string sq[5200], bac[5200];
//		int next[5200];
//		memset(next, 0, sizeof next);
//		int len1 = 0, len2 = 0;
//		GetChinese(keyword, bac, &len1);
//		GetNext(bac, next, len1);
//		GetChinese(r->next->data.detail, sq, &len2);
//		if (Index_KMP(sq, bac, next, len2, len1) !=-1) 
//		{
//			cout << r->next->data.name << endl;
//		}
//		r = r->next;
//	}
	LinkList r=L->next;
	while(r)
	{
		int le1,le2,*len1,*len2,next[MAXLEN];
		le1=le2=0;
		*len1=le1;
		*len2=le2;
		string pattern[MAXLEN],target[MAXLEN];
		GetChinese(keyword,pattern,len2);
		GetChinese(r->data.detail,target,len1);
		int i=Index_KMP(target,pattern,next,le1,le2);
		if(i!=-1)
		{
			cout<<r->data.name<<endl;
		}
		r=r->next;
		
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
}*/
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
	int i=0; 
	next[0]=-1;
	int j=-1;
	while(i<newlength-1)
	{
		if(j==-1||pattern[i]==pattern[j])
		{
			i++;
			j++;
			next[i]=j;	
		}
		else
			j=next[j];		
	}
}

void GetChinese(string target,string ChiKey[],int *len)
{//将汉字存储在数组里,包括了汉字输入法下的标点
	//int j=0;
	for(int i=0;i<target.length();i++)
	{
		char c=target.at(i);
		if(Is_EngChar(c)==1)
		ChiKey[(*len)++]=c;
		else
		{
		ChiKey[(*len)++]=target.substr(i,3);
		i+=2;
		}
	}
	// *len=j;
}

int Index_KMP(string target[], string pattern[], int next[],int len1,int len2)
{//KMP匹配算法,target为主串，pattern为子串
	//匹配成功返回主串中所含子串第一次出现的位置，否则返回-1
	//调用GetNext函数获取模式串的next数组
	int i=0,j=0;
	GetNext(pattern,next,len2);
	while(i<len1&&j<len2)
	{
		if(j==-1||target[i]==pattern[j])
		{
			i++;
			j++;
		}
		else
		{
			j=next[j];
		}
	}
	if(j>=len2)
		return i-j;
	else
		return -1;
}

void SearchInfo(LinkList L,string keyword)
{//调用调用Index_KMP函数进行关键信息查询
	LinkList r=L->next;
	while(r)
	{
		int le1,le2,*len1,*len2,next[MAXLEN];
		le1=le2=0;
		len1=&le1;
		len2=&le2;
		string pattern[MAXLEN],target[MAXLEN];
		GetChinese(keyword,pattern,len2);
		GetChinese(r->data.detail,target,len1);
		int i=Index_KMP(target,pattern,next,le1,le2);
		if(i>=0)
		{
			cout<<r->data.name<<endl;
		}
		r=r->next;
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

