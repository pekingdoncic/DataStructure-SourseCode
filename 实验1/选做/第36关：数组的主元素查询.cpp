#include <iostream>
using namespace std;
int MainElement(int a[],int n)
{//求整数序列a的主元素
  int num=1;
  int key=a[0];
  for(int i=1;i<n;i++)
  {
  	if(a[i]==key)
  		num++;
  	else
  	{  
  		if(num>0)
  			num--;
  		else
  		{
  			key=a[i];
  			num=1;
		  }
  	}
   }
   if(num>0)
   {
   	for(int i=num=0;i<n;i++)
   	{
   		if(a[i]=key)
   			num++;
	}
	if(num>n/2)
		return key;
	else 
		return -1;
	} 
//int i;int flag[100];
//	
//	for(i=0;i<100;i++)
//		flag[i]=0;
//	
//	for(i=0;i<n;i++)
//		flag[a[i]]++;
//	
//	int max=flag[a[0]];
//	for(i=0;i<n;i++)//不能超过数组大小 
//		if(max<flag[a[i]])
//			max=flag[a[i]];
//	for(i=0;i<n;i++)
//		if(flag[a[i]]==max && flag[a[i]]>n/2)
//		{
//			return a[i];
//		}
//		else if(flag[a[i]]==max && flag[a[i]]<=n/2)
//		{
//			return -1;
//			break;
//		}
}

//方法二： 
//int MainElement(int a[],int n){
//	int flag [100];
//	for(int i=0;i<100;i++){
//		flag[i]=0;
//	}
//	for(int i=0;i<n;i++){
//		flag[a[i]]=flag[a[i]]+1;
//	}
//	for(int i=0;i<100;i++){
//		if(flag[i]>n/2)
//		return i;
//	}
//	return -1;
//}
int main()
{
    int n;
    while(cin>>n)
    {
        if(n==0) break;
        int *a=new int[n];
        for(int i=0;i<n;i++)  //输入数据
        {
            cin>>a[i];
        }
        cout<<MainElement(a,n)<<endl;   //输出主元素的值
    }
    return 0;
}

