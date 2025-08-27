#include "iostream"
#include "cstring"
#include <string.h>
#include<bits/stdc++.h>
#include<stdlib.h>
using namespace std;
#define MAXLEN 5000			//串的最大长度
typedef struct
{   
   char *ch;			//存储串的一维数组
   int length;				//串的当前长度   
}HString;


void InputRule(HString ip[],int n)
{//输入n条规则，并将其中的n个ip地址存放到ip数组 
	for(int i=0;i<n;i++)
	{
		ip[i].ch=new char[MAXLEN];	
		char* a=new char [500];
		//char *a=(char *)malloc(sizeof(char)*500);
		cin.getline(a,500);
		//int j=0;
		int z=0;
		//strcpy(ip[i].ch,a);
		for(int j=0;a[j]!='\0';j++)
		{
			if('0'<=a[j]&&a[j]<='9')
			{
				ip[i].ch[z]=a[j];
				z++;
				ip[i].length=z;
			}
			else if(a[j]=='.'&&'0'<=a[j-1]&&a[j-1]<='9') 
			{
				ip[i].ch[z]=a[j];
				z++;
				ip[i].length++;
			}
			
		}
		ip[i].ch[z]='\0';
	cout<<ip[i].ch<<endl;
//	cout<<ip[i].length<<endl;
//	cout<<ip[i].ch[0]<<endl;	
	}
//	for(int i=0;i<n;i++)
//	{
//		string ip1;
//		ip[i].ch=new char [MAXLEN];
//		getline(cin,ip1);
//		int num=16,j;
//		for(j=0;ip1[j]!=' ';j++)
//		{
//			ip[i].ch[j]=ip1[num++];
//		}
//		ip[i].length=j;
//		cout<<"ip: "<<ip[i].ch<<endl;
//	}
}

void InputLog(HString &log,int m)
{//输入m条日志，并合并存放到log
	//log.ch=new char [MAXLEN];
//	char* a=new char [500];
//		int z=0;
//	for(int i=0;i<m;i++)
//	{
//		log.ch=new char[MAXLEN];	
//		//char *a=(char *)malloc(sizeof(char)*500);
//		cin.getline(a,500);
//		//int j=0;
//		//strcpy(log.ch,a);
//		for(int j=0;a[j]!='\0';j++)
//		{
//			if(a[j]=='0'&&a[j+1]==' ')
//			{
//				continue;
//			}
//			else if(a[j]=='.'||a[j]==':'&&'0'<=a[j-1]&&a[j-1]<='9') 
//			{
//				log.ch[z]=a[j];
//				z++;
//				log.length++;
//			}
//			else if('0'<=a[j]&&a[j]<='9')
//			{
//				log.ch[z]=a[j];
//				z++;
//				log.length++;
//			}
//		}
//			cout<<"log: "<<log.ch<<endl;
//	}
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
	cout<<log.ch<<endl;
}

int Index_BF(HString S, HString T)
{//简单模式匹配算法,S为主串(目标串)，T为子串(模式串)。
//匹配成功返回主串中所含子串第一次出现的位置，否则返回-1。
	 int i=0,j=0;
	 //cout<<S.length<<" "<<T.length<<endl;
	 while(i<S.length&&j<T.length)
	 {
	 	if(S.ch[i]==T.ch[j])
	 	{
	 		i++;
	 		j++;
		}
		else
		{
			i=i-j+1;
			j=0;
		}
	 }
//	 cout<<"j: "<<j<<endl;
//	 cout<<"T.length: "<<T.length<<endl;
	 if(j==T.length)
	 	return 1;
	 else
	 	return -1;
}



int main()
{
	int n,m;
    cin>>n>>m;
    //cout<<"n: "<<n<<endl;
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
        if(Index_BF(log,ip[i])!= -1)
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
//	int flag=Index_BF(S,T);
//	cout<<flag<<endl;
//	if(flag)
//		cout<<"founded it"<<endl;
//	else
//		cout<<"No found"<<endl;
    return 0;
}
/*
3 3
protocol:tcp ip:225.93.118.39 msg:"Network intrusion detected."
protocol:tcp ip:152.213.218.150 msg:"Network intrusion detected."
protocol:tcp ip:181.164.101.231 msg:"Network intrusion detected."
Proto Recv-Q Send-Q Local-Address Foreign-Address State
tcp 0 0 36.51.200.67:95403 40.56.49.213:29716 LAST_ACK
tcp 0 0 215.142.133.153:49323 106.54.135.230:18487 CLOSED
*/
/*void InputRule(HString ip[],int n)
{//输入n条规则，并将其中的n个ip地址存放到ip数组 
	for(int i=0;i<n;i++)
	{
//		char a[9];//输入pro 
//		cin>>a;
//		getchar();
//		char b[4];//输入ip 
//		cin>>b;
//		cin>>ip->ch[i];
//		getchar();
//		char msg[4];
//		cin>>msg;
//		char cot[20];
//		cin>>cot;
	cin>>a;
	if()
	}
	//		while(cin>>a&&'0'<=a&&a<='9'||a=='.')
//		{
//			int j=0;
////			//cout<<i<<endl;
//			if('0'<=a&&a<='9'||a=='.')
//			{
////				ip[i].ch[j]=a;
////				j++;
//				s.push_back(a);
//			}		
//		}
//		for(int j=0;j<MAXLEN;j++)
//		{
//			cout<<ip[j].ch<<endl;
//		}
	//cout<<ip[i].ch<<endl;
	//	for(int i=0;i<n;i++)
//	{
//		
//	}	
	//char a;
	//string s;
	//getline(cin,ip.ch[i]);
}
for(int i=0;i<n;i++)
	{
		ip[i].ch=new char[MAXLEN];	
		char* a=new char [500];
		//char *a=(char *)malloc(sizeof(char)*500);
		cin.getline(a,500);
		//int j=0;
		//int z=0;
		strcpy(ip[i].ch,a);
//		for(int j=0;a[j]!='\0';j++)
//		{
//			if('0'<=a[j]&&a[j]<='9')
//			{
//				ip[i].ch[z]=a[j];
//				z++;
//				ip[i].length=z;
//			}
//			else if(a[j]=='.'&&'0'<=a[j-1]&&a[j-1]<='9') 
//			{
//				ip[i].ch[z]=a[j];
//				z++;
//				ip[i].length++;
//			}
//			
//		}
//		ip[i].ch[z]='\0';
//		z=0;
	//cout<<ip[i].ch<<endl;
//	cout<<ip[i].length<<endl;
//	cout<<ip[i].ch[0]<<endl;	
	}

*/
