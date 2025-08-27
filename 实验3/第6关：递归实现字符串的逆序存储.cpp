#include<iostream>
#include<cstring>
#define MAXSIZE 100
using namespace std;
void Reverse(char *a,int n)//n为长度 
{//递归实现字符串的逆序存储
//	char t;
//	int i=n;
////	int i=0;
//	if(i==n/2)
//		return ;
//	else
//	{
//		t=a[n-i-1];
//		a[n-i-1]=a[i];
//		a[i]=t;
//		Reverse(a,i-2);
//	}

//	static int i;
//	if(i==n/2)
//		return ;
//	else
//	{	
//		char t;
//		t=a[n-i-1];
//		a[n-i-1]=a[i];
//		a[i]=t;
//		i++;
//		Reverse(a,n);
//	}

//	char t;
//	for(int i=0;i<n/2;i++)
//	{
//		t=a[n-i-1];
//		a[n-i-1]=a[i];
//		a[i]=t;
//	}
//	return;
 	if(n == ((int)strlen(a) / 2)) 
 	{
		return ;
	}
	else 
	{
		char t;
		t = a[n - 1];
		a[n - 1] = a[(int)strlen(a) - n];
		a[(int)strlen(a) - n] = t;
		cout<<"首元素地址： "<<(int)strlen(a)<<endl;
		//cout<<strlen(a)<<endl; 
		cout<<n<<endl;
	}
	Reverse(a, n - 1);
	return ;
}

//void Reverse(char *a,int n)//n为长度 
//{
////	for(int i=0;i<n/2;i++)
////	{
////		char t;
////		t=a[i];
////		a[i]=a[n-i-1];
////		a[n-i-1]=t;
////	}
//	if(n==((int)strlen(n)/2))
//		return; 
//	else
//	{
//		char t;
//		t=a[n-1];//末尾元素！
//		a[n-1]=a[] 
//	}
//}
int main()
{
	char a[MAXSIZE];
	while(cin>>a)
	{
		if(strcmp(a,"0")==0) break;
		int i=0;
		while(a[i]!='\0') i++;  //统计字符数
		Reverse(a,i);
		cout<<a<<endl;  //输出字符数组
	}
	return 0;
}


