 #include <iostream>
using namespace std;
void Reverse(int R[],int left,int right)
{//将数组R中的数据原地逆置
 int i = left, j = right, temp; // i为左边界，j为右边界
	while (i < j) 
	{
		temp = R[i];
		R[i] = R[j];
		R[j] = temp;
		i++;
		j--;
	}
}
//void LeftShift(int R[],int n,int p)
//{//将长度为n的数组R中的数据循环左移p个位置
//   int a[p];
//   if(p != 0){//判断数组循环左移是否为一个整循环 ，若不是，进行左移；若是，无需移动 
//		for(int i=0;i<p;i++){
//			a[i]=R[i];
//		}//将左移溢出的元素（也就是需要循环移动到数组后面的元素）存放在另一个数组a中
//		for(int i=0;i<n-p;i++)
//		{
//			R[i]=R[i+p];
//		}//将剩余元素逐个左移
//		for(int i=0;i<p;i++){
//			R[n-p+i]=a[i];
//		}//将数组a中的元素复制到原数组的后面
//	} 
//}
void LeftShift(int R[],int n,int p){
	
	int pos=p%n; 
	cout<<"pos: "<<pos<<endl;
	int a[pos];
	if(pos!=0){
		for(int i=0;i<pos;i++){
			a[i]=R[i];
		}
		for(int i=0;i<n;i++){
			R[i]=R[i+pos];
		}
		for(int i=0;i<pos;i++){
			R[n-pos+i]=a[i];
		}
	} 
}
void PrintA(int R[],int n)
{//依次输出数组中的数据
   for(int i=0;i<n;i++)
   {
       if(i==n-1)
        {
         cout<<R[i];
         break;
        }
   	  cout<<R[i]<<" ";
   }
   cout<<endl;
}
int main()
{
    int n;
    while(cin>>n)
    {
        if(n==0) break;
        int *R = new int[n];
        for(int i=0;i<n;i++)  //输入数据
        {
            cin>>R[i];
        }
        int p;          //p代表将R中的序列循环左移p个位置
        cin>>p;
        LeftShift(R,n,p);         //数组的循环左移
        PrintA(R,n);            //输出数据
    }
    return 0;
}

