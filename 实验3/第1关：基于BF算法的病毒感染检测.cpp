 #include<iostream>
#include<fstream>
#include<string.h>
using namespace std;
#define MAXSIZE 2000

//- - - - - 串的堆式顺序存储结构- - - - - 
typedef struct
{   
   char *ch;				//若是非空串，则按串长分配存储区，否则ch为NULL   
   int length;			//串的当前长度   
}HString; 

int Index_BF(HString S,HString T,int pos)
{//返回模式T在主串S中第pos个字符开始第一次出现的位置。若不存在，则返回值为0 
 //其中，T非空，1≤pos≤StrLength(S) 
//	int i=pos,j=0;
//	while(i<S.length&&j<T.length)
//	{
////		if(strcmp(S.ch[i],T.ch[i])==0)
//		if(S.ch[i]==T.ch[j])
//		{
//			i++;
//			j++;
//			cout<<j<<endl;
////			cout<<"S.ch[i]: "<<S.ch[i]<<"T.ch[j]: "<<T.ch[j]<<endl;
//		}
//		else
//		{
//			//cout<<"1"<<endl;
//			i=i-j+2;
//			//cout<<"i: "<<i<<endl; 
//			j=0;
//		}
//	 } 
////	 cout<<"j: "<<j<<endl;
//cout<<endl; 
//	 if(j>T.length)
//	 {
////	 	cout<<S.length+pos<<endl;
//	 		return 1;
//	 }
//	 
//	 else 
//	 	return 0;
	int i=pos,j=0;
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
	if(j==T.length)
			return 1;
		else
			return 0;
} 


bool Virus_detection(HString Virus,HString Person)
{//判断是否匹配，如果可以，返回true，否则返回false 
//模式匹配算法调用Index_BF函数 
	int flag=0,i;
	char t;
//	for(i=0;i<Virus.length;i++)
//	{
		if(Index_BF(Person,Virus,0)==1)
		{
			flag=1;
			//break;
		}
//		else
//			{
//				t=Virus.ch[0];
//				int j;
//				for(j=0;j<Virus.length-1;j++)
//					Virus.ch[j]=Virus.ch[j+1];
//				Virus.ch[j]=t;
//			}
//	}
//if(Index_BF(Person,Virus,0)==1)
//		{
//			flag=1;
//			//break;
//		}
	if(flag==0)
		return false;
	else
		return true;



//	int pos=0,flag=0,m;
//	for(int i=pos;i<=Virus.length;i++)
//	{
//		m=Index_BF(Person,Virus,pos);
//		if(m==1)
//		{
//			flag=1;	
//			break;
//		}
//		else if(m==0)
//		{
//			char t=Virus.ch[0];
//			int j;
//			for(j=0;j<Virus.length-1;j++)
//			{
//				Virus.ch[j]=Virus.ch[j+1];
//			}
//			Virus.ch[j]=t;
//			//cout<<i<<endl;
//		}
//	//if(Index_BF(Person,Virus,pos)==0&&i<=Virus.length)		
//	}
//	if(flag==1)
//		return true;
//	else
//		return false;
//	
//	int i,j,flag=0;
//	HString s,p;
//	s.ch=new char[Virus.length+1];
//	p.ch=new char[Person.length+1]; 
//	for(i=1;i<=Virus.length;i++)
//			s.ch[i]=Virus.ch[i-1];
//		s.ch[Virus.length+1]='\0';
//		for(i=Person.length;i<2*(Person.length);i++)
//			Person.ch[i]=Person.ch[i-Person.length];
//		Person.ch[2*Person.length]='\0';
//		for(i=0;i<Person.length;i++)
//		{
//			for(j=1;j<=Person.length;j++)
//				p.ch[j]=Person.ch[i+j-1];
//			p.ch[Person.length+1]='\0';
//			if(Index_BF(s,p,0))
//			{
//				flag=1;
//				break;
//			}	
//		}
//	if(flag==1)
//		return true;
//	else
//		return false;
}


int main()
{
	 int num,m,flag,i,j; char Vir[1000];
    HString Virus,Person;
    char a[MAXSIZE],b[MAXSIZE];//a存入病毒的DNA序列，b存入人的DNA序列
	 while(cin>>a>>b)
	{
	   Virus.ch=new char[1000];
      Person.ch=new char[1000];
	   if(strcmp(a,"0")==0&&strcmp(b,"0")==0)
         break;
	   strcpy(Virus.ch,a);
	   strcpy(Person.ch,b);
      Virus.length=strlen(Virus.ch);
	   Person.length=strlen(Person.ch);
      if(Virus_detection(Virus,Person))
         cout<<"YES"<<endl;
      else
         cout<<"NO"<<endl;
    }//while
	return 0;
}
	
/*
abbab abbabaab
baa cacdvcabacsd
abc def
abbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbba
adsfasdfasdfa asdfasdfhsdfjlahsdfjhaljdfahdsf
adsfadfasdfasdf asdfasdfasdfasdfasdfasdfasd
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghiabcdefghijklnmop
qrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghiabcdefghijklnmopqrstuv
wxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghiabcdefghijklnmopqrstu
vwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghiabcdefghijklnmopqrstuvw
xyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghiabcdefghijklnmopqrstuvwx
yz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghiabcdefghijklnmopqr
stuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghiabcdefghijklnm
opqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghiabcdefghijklnmop
qrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghiabcdefghijklnmopqr
stuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghiabcdefghijklnmop
qrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
abcdefghijklnmopqrstuvwxyz klnmopqrstabcdefghijrstuvwxyzopqrstuv
abcdefghijklnmopqrstuvwxyz jklnmopqrstuvwxyzabcdefghi
cvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvc
0 0
*/

/*
YES
YES
NO
YES
NO
NO
NO
YES
NO
YES
NO
YES
NO
YES
NO
YES
NO
YES
NO
YES
NO
YES
NO
YES
YES
YES
NO
YES
NO
YES
YES
YES
NO
YES
NO
YES
YES
YES
NO
YES
NO
YES
YES
YES
NO
YES
NO
YES
YES
YES
NO
YES
NO
YES
YES
YES
NO
YES
NO
YES
NO
YES
NO
YES
NO
YES
YES
YES
NO
YES
NO
YES
NO
YES
NO
YES
NO
YES
YES
*/




