#include<iostream>
#include<cstring>
using namespace std;
void Count(string c,int b[])
{//统计字符出现的频度
   int length=c.length();
   for(int i=0;i<length;i++)
   {
   if('0'<=c[i]&&c[i]<='9')    //字符0的ASCII码为48，字符9的ASCII码为57
        b[int(c[i])-48]++;    	//b[0]-b[9]存储0-9的个数
    else if('A'<=c[i]&&c[i]<='Z')//字符A的ASCII码为65，字符Z的ASCII码为90
        b[int(c[i])-55]++;    	
	}
	for(int i=0;i<36;i++)
	{
		if(i<=9)
		{
		if(b[i]!=0)
			cout<<char(i+48)<<":"<<b[i]<<endl;
		}
		else
		{
			if(b[i]!=0)
			cout<<char(i+55)<<":"<<b[i]<<endl;
		}
	}
   return;
}
int main()
{
    string c;     //存储输入的字符串
    while(cin>>c)
    {
        if(c=="0") break;
        int *b=new int[36]{0};        	//存储对应字符的个数
        Count(c,b);
    }
    return 0;
}

