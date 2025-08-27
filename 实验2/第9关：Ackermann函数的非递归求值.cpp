#include<iostream>
using namespace std;
#define MAXSIZE 100
int Ack(int m, int n)
{//Ackermann函数的非递归求值
//	for(int i=m;i>0;i--)
//	{
//		for(int j=n;j>0;j--)
//		{
//			if(n==0)
//			{
//				
//			}
//		}
//	}
	int akm[m+1][100];
    for(int j=0;j<100;j++)
        akm[0][j]=j+1;
    for(int i=1;i<=m;i++)
    {
        akm[i][0]=akm[i-1][1];
        for(int j=1;j<100;j++)
            akm[i][j]=akm[i-1][akm[i][j-1]];
    }
    return (akm[m][n]);

}
int main()
{
	int m,n;
	while(cin>>m>>n)
    {
        if(m==0&&n==0) break;
        cout<<Ack(m,n)<<endl;
    }
	return 0;
}

