#include <iostream>
using namespace std;
//int Search_Mid(int A[], int B[], int n)
//{//求解两个升序序列的中位数
//     int s1=0,e1=n-1,s2=0,e2=n-1;
//    while(s1<e1&&s2<e2)
//    {
//        int mid1=(s1+e1)/2;
//        int mid2=(s2+e2)/2;
//        if(A[mid1]==B[mid2])			//A与B相等，返回
//        {
//            cout<<A[mid1]<<endl;
//            break;
//        }
//        if(A[mid1]<B[mid2])			//A小B大，删除A的左侧，删除B的右侧
//        {
//            if((e1-s1)%2==0)    		//根据奇偶来判断中位数是否删除
//                s1=mid1;
//            else
//                s1=mid1+1;
//            e2=mid2;
//        }
//        else                    		//A大B小，删除A的右侧，删除B的左侧
//        {
//            if((e2-s2)%2==0)    		//根据奇偶来判断中位数是否删除
//                s2=mid2;
//            else
//                s2=mid2+1;
//            e1=mid1;
//        }
//    }
//    if(A[s1]<B[s2])               		//输出更小值
//        return A[s1];
//    else 
//        return B[s2];
//}
int Search_Mid(int A[], int B[], int n){
	int s1,s2,e1,e2;
	 s1=s2=0;
	 e1=e2=n-1;
	 while(s1<e1&&s2<e2){
	 	int mid1=(s1+e1)/2;
	 	int mid2=(s2+e2)/2;
	 	if(A[mid1]==B[mid2]){
		 	return A[mid1];
		 }
		else if(A[mid1]<B[mid2]){
			if((e1-s1)%2==0)
				s1=mid1;
			else
				s1=mid1+1;
			e2=mid2;
		}
		else {
			if((e2-s2)%2==0)
				s2=mid2;
			else
				s2=mid2+1;
			e1=mid1;
		}
	 }
	 if(A[s1]<B[s2])
	 	return A[s1];
	else	
		return B[s2];
}
void Input(int a[],int n)
{//读入序列
    for(int i=0;i<n;i++)
        cin>>a[i];
}
int main()
{
    int n;
    while(cin>>n)
    {
        if(n==0) break;
        int A[n],B[n];
        Input(A,n);
        Input(B,n);
        cout<<Search_Mid(A,B,n)<<endl;
    }
    return 0;
}


