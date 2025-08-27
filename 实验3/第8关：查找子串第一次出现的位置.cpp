#include<iostream>
#include<string.h>
using namespace std;
int strstr(string s1,string s2)
{//查找子串第一次出现的位置
   for(int i=0;i<s1.length();i++)
   {
		int j1 = i;
		int j2 = 0;
		while(s1[j1] == s2[j2])
		{
			if(j2 == s2.length()-1) 
				return i;
			j1++;
			cout<<"j1: "<<j1<<endl;
			j2++;
			cout<<"j2: "<<j2<<endl;
		}
		cout<<"length: "<<s2.length()<<endl;
		//if(j2 == s2.length()) return i;
	}
	return -1;
}
int main()
{
	string s1, s2;
	while(cin>>s1>>s2)
	{
	    if (s1=="0"&&s2=="0") break;
        int pos=strstr(s1,s2);
        cout<<pos<<endl;
	}
	return 0;
}



