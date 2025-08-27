#include<iostream>
#include<string>
#include "cstring"
#include<bits/stdc++.h>
using namespace std;
#define ASCII_SIZE 256     //ASCII码共256位，可表示所有字符，作为坏字符数组的大小
#define MAXLEN 5000			//串的最大长度
typedef struct
{   
   char *ch;				   //存储串的一维数组
   int length;				   //串的当前长度   
}HString;

void InputRule(HString ip[],int n)
{//将输入的n个ip地址存放到ip数组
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
//	for(int i=0;i<n;i++)
//		{
//			string ip1;
//			ip[i].ch=new char [MAXLEN];
//			getline(cin,ip1);
//			int num=16,j;
//			for(j=0;ip1[j]!=' ';j++)
//			{
//				ip[i].ch[j]=ip1[num++];
//			}
//			ip[i].length=j;
//		}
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
					ip[i].ch[m]=s[m+j+3];
				ip[i].length=m;
				break;
			}
		}
	}
}

void InputLog(HString &log,int m)
{//将输入的m条日志合并存放到log，返回log的总长度
//	int j=0;
//	for(int i=0;i<m;i++)
//	{
//		char *temp=new char [MAXLEN];
//		cin.getline(temp,500);
//		for(int k=0;k<strlen(temp);k++)
//		{
//			log.ch[j++]=temp[k];
//		}
//	}
//	log.length=j;
	log.length=0;
	log.ch=new char[MAXLEN];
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
	//bc=new int [ASCII_SIZE];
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
	//int n = strlen(pattern.ch);
	for(int i=0;i<pattern.length-1;i++)
    {
        suffix[i]=-1;
        prefix[i] = false;
    }
    for(int i=0;i<pattern.length-1;i++)
    {
        int j=i;
        int k=0;
        while (j >= 0 && pattern.ch[j] == pattern.ch[pattern.length- 1 - k])//和最后一个字符对比，相等则倒数第二个
		{
			j--;
			k++;
			suffix[k] = j+1;//如果k=1，则是一个字符长度的后缀对应匹配位置的值
		}
		if (j == -1)//说明有前缀字符对应
			prefix[k] = 1;
	}
}

int getGSMove(int *suffix,bool *prefix,int bc_pos,int pattern_length)
{//利用suffix和prefix数组，返回好后缀移动的次数
//bc_pos表示坏字符BC的位置（后一位为好后缀起点位置）
	int len=pattern_length-bc_pos-1;//好字符的长度，因为index为坏字符位置，所以要多减1
	if (suffix[len] != -1)//当前len长度的后缀坏字符串前边有匹配的字符
	{
		return bc_pos+1-suffix[len];//后移位数 = 好后缀的位置(index + 1) - 搜索词中的上一次出现位置
	}
	//index为坏字符，index+1为好后缀，index+2为子好后缀
	for (int i = bc_pos+2;i<pattern_length;i++)
	{
		if (prefix[pattern_length-i])//因为prefix从1开始
			return i;//移动当前位置离前缀位置，acba-对应a移动3
	}
	return 0;
}

int Index_BM(HString str,HString pattern)
{//在str.ch中匹配pattern.ch，匹配成功返回主串中所含子串第一次出现的位置，否则返回-1。
//分别求坏字符数组bc和好字符数组suffix、prefix，分别计算两个策略的移动位数，取大值作为最终移动位数
	int n = str.length;
	int m = pattern.length;
	//cout<<"n: "<<n<<" m: "<<m<<endl;
	int bc[ASCII_SIZE];//坏字符数组
	int* suffix=new int [m]; //= (int *)malloc(sizeof(int) * m);
	bool* prefix=new bool [m]; //= (bool *)malloc(sizeof(bool) * m);;
	getBC(pattern, bc);
	getGS(pattern, suffix, prefix);
	int i = 0;
	while (i<=n-m)
	{
//		cout<<"i: "<<i<<endl;
//		cout<<"n-m "<<n-m<<endl; 
		int j = 0;
		for (j =m-1; j>= 0; j--)
		{
			//cout<<"j: "<<j<<endl;
			if (pattern.ch[j] != str.ch[i + j])//从后往前匹配str和pattern
				break;
		}
		if (j < 0)//匹配结束
		{
			delete suffix;
			delete prefix;
			return i;
		}
		else     
		{
			int numBc=j-bc[str.ch[i + j]];//bc移动的位数
			int numGs=0;
			if (j<m-1)//最后一个字符就是坏字符，无需判断好字符
			{
				numGs = getGSMove(suffix, prefix, m, j);//Gs移动的位数
			}
			i+=numBc>numGs?numBc:numGs;
			//cout<<"numBc: "<<numBc<<"numGs: "<<numGs<<endl;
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
//	for(int i=0;i<n;i++)
//	{
//		cout<<"ip.length "<<ip[i].length<<endl;
//	}
	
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
	
//	HString S,T;
//	S.ch=new char [MAXLEN];
//	T.ch=new char [MAXLEN];
//	cin>>S.ch>>T.ch;
////	cout<<S.ch<<endl;
////	cout<<T.ch<<endl;
//	S.length=strlen(S.ch);
//	T.length=strlen(T.ch);
//	int flag=Index_BM(S,T);
//	cout<<"flag: "<<flag<<endl;
//	if(flag==-1)
//		cout<<"No found"<<endl;
//	else
//		cout<<"founded it"<<endl;
    return 0;

}
