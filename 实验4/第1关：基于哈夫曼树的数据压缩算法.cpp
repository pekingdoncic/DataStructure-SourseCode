#include<iostream>
#include<string.h>
#define MAXSIZE 100
using namespace std;
typedef struct
{//哈夫曼树结点的形式
	int weight;               //结点的权值
	int parent,lchild,rchild;  //结点的双亲、左孩子、右孩子的下标
}HTNode,*HuffmanTree;       //动态分配数组存储哈夫曼树
typedef char **HuffmanCode;   //定义编码表类型
int Search(char a[],char ch)
{//查找数组中字符ch所在的位置，返回数组下标，否则返回-1
	for(int i=0;i<MAXSIZE;i++)
	{
		if(a[i]==ch)
			return i+1;
	}
	return -1; 
}
int l;
void Sort(char a[],int b[],int len)
{//按ASCII码冒泡排序
//	for(int i=0;i<len;i++)
//	{
//		b[i]=a[i]; 
//	}
	for(int i=0;i<len;i++)
	{
		for(int j=0;j<len-i-1;j++)
		{
			if(a[j]>a[j+1])
			{
				char c;
				int d;
				c=a[j];
				d=b[j];
				a[j]=a[j+1];
				b[j]=b[j+1];
				a[j+1]=c;
				b[j+1]=d;
			}
		}
	}
}
//void Select_min(HuffmanTree HT,int n,int &s1,int &s2)
//{// 在HT[k](1≤k≤i-1）中选择两个其双亲域为0且权值最小的结点，并返回它们在HT中的序号s1和s2
//	int min1=MAXSIZE,min2=MAXSIZE;
//	for(int i=1;i<=n;i++)
//	{
//		if(HT[i].parent==0)
//		{
//			if(min1>HT[i].weight)
//			{
//				min1=HT[i].weight;
//				s1=i;
//			}
//		}
//	}
//	for(int i=1;i<=n;i++)
//		{
//			if(HT[i].parent==0&&i!=s1)
//			{
//				if(min2>HT[i].weight)
//				{
//					min2=HT[i].weight;
//					s2=i;
//				}
//			}
//		}
//}
void Select_min(HuffmanTree HT,int n,int &s1,int &s2)
{// 在HT[k](1≤k≤i-1）中选择两个其双亲域为0且权值最小的结点，并返回它们在HT中的序号s1和s2
	int min1=MAXSIZE;
	int min2=MAXSIZE;
	for(int i=1;i<=n;i++)
	{
		if(HT[i].parent==0)
		{
			if(HT[i].weight<min1)
			{
				min1=HT[i].weight;
				s1=i;
			}
	}
		
	}
	for(int i=1;i<=n;i++)
	{
		if(HT[i].parent==0)
		{
		if(HT[i].weight<min2&&i!=s1){
			min2=HT[i].weight;
			s2=i;
			}
		} 
	}
}
int m;
//void CreateHuffmanTree(HuffmanTree &HT,int n,int b[])
//{//构造哈夫曼树HT
//	if(n<=1)
//		return;
//	m=2*n-1;
//	HT=new HTNode[m+1];
//	for(int i=1;i<=m;i++)
//	{
//		HT[i].parent=0;
//		HT[i].lchild=0;
//		HT[i].rchild=0;
//	}
//	for(int i=1;i<=n;i++)
//		cin>>HT[i].weight;
//	
//	for(int i=n+1;i<=m;++i)
//	{
//		int s1,s2;
//		Select_min(HT,i-1,s1,s2);
//		HT[s1].parent=i;
//		HT[s2].parent=i;
//		HT[i].lchild=s1;
//		HT[i].rchild=s2;
//		HT[i].weight=HT[s1].weight+HT[s2].weight;
//	}
//}
void PrintHT(HuffmanTree ht);
void CreateHuffmanTree(HuffmanTree &HT,int n,int b[])
{//构造哈夫曼树HT 
	m=2*n-1;//总结点数！ 
	HT=new HTNode [m+1];
	for(int i=1;i<=m;i++)
	{
		HT[i].parent=0;
		HT[i].lchild=0;
		HT[i].rchild=0;
		//HT[i].weight=b[i-1]; 
	}
	int k=0;
	for(int i=1;i<=n;i++){
		if(b[k])
		{
			HT[i].weight=b[k];
			k++;
		}
	}
	PrintHT(HT);
	for(int i=n+1;i<=m;i++){
		//TODO
		int a,b;
		Select_min(HT,i-1,a,b);
		HT[a].parent=i;
		HT[b].parent=i;
		HT[i].lchild=a;
		HT[i].rchild=b;
		//cout<<HT[a].weight<<" "<<HT[b].weight<<endl;
		HT[i].weight=HT[a].weight+HT[b].weight;
		//cout<<HT[i].weight<<endl;
		if(i==m)
		{
			HT[i].parent=0;
		}
	}
}
void CreateHuffmanCode(HuffmanTree HT,HuffmanCode &HC,int n)
{//从叶子到根逆向求每个字符的哈夫曼编码，存储在编码表HC中
	cout<<"n: "<<n<<endl;
	HC=new char* [n+1];
	char *ch;
	ch=new char [n];
	ch[n-1]='\0';
	for(int i=1;i<=n;i++)
	{
		int start=n-1;
		int c=i;
		int father=HT[c].parent;
		while(father!=0)
		{	
			start--;
			if(HT[father].lchild==c){
				ch[start]='0';	
			}
			else if(HT[father].rchild==c){
				ch[start]='1';
			}	
			c=father;
			father=HT[father].parent;
		}
		HC[i]=new char[n-start];
		strcpy(HC[i],&ch[start]); 
	}
}
void CharFrequency(char ch[],char a[],int b[],int &j)
{//统计词频,j为不同字符的个数，也是a，b数组的长度！要理解！
	int i=0; 
	while(ch[i]!='\0')
	{
		int k;
		bool flag=false;
		for(k=0;k<j;k++)
		{
			if(a[k]==ch[i])
			{
				b[k]++;
			//	cout<<b[k]<<endl;
				flag=true;
				break;
			}
		}
		//cout<<"j: "<<j<<endl;
		if(flag==false){
			a[j++] = ch[i];
			b[j - 1]++;
		}
		i++;	
	}
	l=j;
}
void PrintHT(HuffmanTree ht)
{//输出哈夫曼树的存储结构的终态
	 for (int i = 1; i <= 2*l-1; i++) 
	    {
	        cout << i << " ";
	        cout << ht[i].weight << " ";
	        cout << ht[i].parent << " ";
	        cout << ht[i].lchild << " ";
	        cout << ht[i].rchild << endl;
	    }
	
}
void PrintHC(HuffmanCode hc,char tmp[],int n)
{//输出每个字符的哈夫曼编码
	 int j = 0;
	    for (int i = 1; i <= n; i++) 
	    {
	        if (i != n) 
	        {
	            for (; j < 26; j++)                       // 保证tmp［j]有值
	                if (tmp[j]) 
	                {
	                    printf("%c:%s ", tmp[j], hc[i]);
	                    j++;
	                    break;
	                }
	        } 
	        else                                            // 处理末尾空格
	        {
	            for (; j < 26; j++) 
	            {
	                if (tmp[j]) 
	                {
	                    printf("%c:%s\n", tmp[j], hc[i]);
	                    break;
	                }
	            }
	        }
	    }
	
} 

int main()
{
	char ch[MAXSIZE];
	int i,j;
	while(cin>>ch)
	{
		if(ch[0]=='0') break;
		HuffmanTree HT;
		char a[MAXSIZE]={'\0'};
		int b[MAXSIZE]={0};
		j=0;      //j统计不同字符的数量
		//cout<<b[0]<<endl; 
		CharFrequency(ch,a,b,j);   //统计词频
		
		Sort(a,b,j);     //按ASCII码冒泡排序
//		for(int i=0;i<j;i++){
//							cout<<b[i]<<" ";
//						}
		for(i=0;a[i]!='\0';i++)   //输出统计出来的字符和出现频率
		{
			if(a[i+1]!='\0')
				cout<<a[i]<<":"<<b[i]<<" ";
			else
				cout<<a[i]<<":"<<b[i]<<endl;
		}
		//cout<<endl;
//		//构造哈夫曼树
		CreateHuffmanTree(HT,i,b);    //构造哈夫曼树HT
		PrintHT(HT);      //输出哈夫曼树的存储结构的终态
//		//哈夫曼编码
		HuffmanCode HC;    //编码表HC
		CreateHuffmanCode(HT,HC,j);
		PrintHC(HC,a,j);    //输出每个字符的哈夫曼编码
//		int k;
//		for(i=0;ch[i]!='\0';i++)    //输出编码后的字符串
//		{
//			for(k=0;k<j;k++)
//			{
//				if(ch[i]==a[k])
//					cout<<HC[k+1];
//			}
//		}
//		cout<<endl;
//		cout<<ch<<endl;//输出解码后的字符串（与输入的字符串相同）
	}
	return 0;
}


