#include<bits/stdc++.h>
#include<string>

using namespace std;
struct Plant
{
	//植物信息定义 
	string name;										//植物名称 
	string sname;										//学名
	string place[100];									//分布地 
	string detail;										//详情描述 
};


typedef struct LNode
{
    Plant data;    	   //结点的数据域   
    struct LNode *next; //指针域
}LNode,*LinkList;

void ReadFile(LinkList &L,string filename)
{//读取文件，将数据存入链表L
		ifstream is;
	if(!is)
		exit(0);
	is.open(filename.c_str());
	string line;
	string s;
	int flag=0;
	LinkList r=L;
	while(getline(is,line))
	{
		Plant temp;
		stringstream ss(line);
		string s;
		flag=0;
		while(getline(ss,s,'#'))
		{
			if(flag==0) temp.name=s;
			if(flag==1) temp.sname=s;
			if(flag==2) 
			{
				stringstream ssplace(s);
				string place;
				int placenum=0;
				while(getline(ssplace,place,'@'))
				{
					temp.place[placenum]=place;
					placenum++;
				}
			}
			if(flag==3) temp.detail=s;
			flag++;
		}
		LinkList q=new LNode;
		q->data=temp;
		q->next=NULL;
		r->next=q;
		r=q;
	}
	is.close();
}


int Is_EngChar(char c)
{//判断是否为英文字符，若是，则返回1，不是则返回0
    if((c>='0'&&c<='9')||(c>='a'&&c<='z'||(c>='A'&&c<='Z'))||c=='='||c=='!'||c=='?'||c=='_'||c=='{'||c=='}'||c==','|| c==';'||c=='-' || c=='/'||c=='('||c==')'|| c==':'||c=='×'||c=='['||c==']'||c=='.'|| c=='I')
        return 1;
    else
        return 0;
}

int Index_BF(string S,string T,int pos)
{//返回模式T在主串S中第pos个字符开始第一次出现的位置。若不存在，则返回值为0 
 //其中，T非空，1≤pos≤S.length
 //为判断是否为汉字，需调用Is_EngChar函数
//	int i=pos,j=0;
//	while(i<=S.length()&&j<=T.length())
//	{
//		int pds=Is_EngChar(S[i]);
//		int pdt=Is_EngChar(T[i]);
//		if(pds==pdt)
//		{
//			//cout<<"1"<<endl;
//			if(S[i]==T[j])
//			{
//				i++;
//				j++;
//			}
//			else
//			{
//				i=i-j+1;
//				j=0;
//			}
//			if(j>T.length())
//			{
//				cout<<"1"<<endl;
//				return i-T.length();
//			}
//			else
//				return 0;
//		}
//		else 
//			return 0;
//		else if(pds==1&&pdt==0)
//			return 0;
//		else if(pds==0&&pdt==1)
//			return 0;
//		else
//		{
//			if(S[i]==T[j]&&S[i+1]==T[j+1])
//			{
//				i+=2;
//				j+=2;
//			}
//			else
//			{
//				i=i-j+1*3;
//			}
//			if(j>T.length())
//				return i-T.length();
//			else
//				return 0;
//		}
//	}

//	if(pos<1||pos>S.length())
//		return 0;
//	for(int i=pos-1;i<S.length()-T.length();i++)
//	{
//		char c1=S.at(i);
//		int b1=Is_EngChar(c1);
//		int j=0;
//		char c2=T.at(j);
//		int b2=Is_EngChar(c2);
//		while((j<T.length())&&(b1==b2))
//		{
//			c1=S.at(i);
//			c2=T.at(j);
//			b1=Is_EngChar(c1);
//			b2=Is_EngChar(c2);
//			if(c1==c2)
//			{
//				i++;
//				j++;
//			}
//			else break;
//		}
//		if(j>T.length())
//			return(i-j+1);
//		i=i-j;
//	}
//		return 0;

	int i = pos,j =0;
	while(i <S.length() && j <T.length())
	{
		if(S[i] == T[j])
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
	if(j >= T.length ())
		return i-T.length();
	else 
		return 0;
} 

void SearchInfo(LinkList L,string keyWord)
{//调用Index_BF算法进行关键信息查询
	LinkList r=L;
	while(r)
	{
	int i=Index_BF(r->data.detail,keyWord,'0');
		if(i!=0)
		{
			cout<<r->data.name<<endl;
		}
		r=r->next;
	}
}

void InitList(LinkList &L)
{//构造一个空的单链表L
    L=new LNode;
    L->next=NULL;
}
void show(LinkList L)
{
	while(L)
	{
		cout<<L->data.sname<<endl;
	L=L->next;	
	}	
}
int main()
{
	string keyWord;
	//keyWord="雄蕊";
//	cout<<keyWord[0]<<keyWord[1]<<keyWord[2]<<keyWord[3]<<endl;
//	string ss="班";
//	if(ss[0]==keyWord[0]&&ss[1]==keyWord[1])
//		cout<<ss[0]<<ss[1]<<endl; 
	cin>>keyWord;
	LinkList L;
	InitList(L); 
	//读plant.txt文件
	string filename="plant.txt"; 
	ReadFile(L,filename); 
	//show(L);
	SearchInfo(L,keyWord);        
	return 0;
}




