#include<bits/stdc++.h>
#define MAXSIZE 10000
#define m 6600											//?????? 
using namespace std;
struct Plant{											//?????? 
	string name;										//?? 
	string sname;										//??
	string place[100];									//??? 
	string detail;										//???? 
};
typedef struct
{            								//?????????????
	Plant *key;
	int length;
}HashTable;
void InitHT(HashTable &HT)
{   							
	//散列表初始化 
	HT.key=new Plant [MAXSIZE]; 
	HT.length=0;
}
int H(string sname)
{
	//实现散列函数：字符串sname中各字符的下标（从0开始）的平方乘以字符对应的ASCII码值，相加后与6599取余 
	int sum=0;
    for(int i=0;i<sname.length();i++)
	{
//		if(sname[i]>='a'&&sname[i]<='z')
//			sum+=i*(int(sname[i]-'a'+1)*int(sname[i]-'a'+1));
//		else
//			sum+=i*(int(sname[i]-'A'+1)*int(sname[i]-'A'+1));
	sum+=i*int(sname[i])*int(sname[i]);
	}
	return sum%6599;
}
void HTInsert(HashTable &HT,Plant p,int &sumCmp)
{
	//往散列表中插入新的植物p
    //在插入的过程中统计总的比较次数sumCmp
    int i=H(p.sname);
	while(HT.key[i].sname!="")
	{
		i++;
		sumCmp++;
		if(i==6600)
		i=0;
	}
		HT.key[i]=p;
		sumCmp++;
		HT.length++;
} 
void ReadFile(HashTable &HT,int &sumCmp,string filename)
{
	//读取plant.txt文件，调用HT函数将每条植物数据插入散列表 
 	ifstream is;
	if(!is)
		exit(0);
	is.open(filename.c_str());
	string line;
	string s;
	int flag=0;
	int j=0;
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
				//temp.placenum=placenum;
			}
			if(flag==3) temp.detail=s;
			flag++;
		} 
		j++;
		HTInsert(HT,temp,sumCmp);
	}
	is.close();
}
int SearchHash(HashTable HT,string key)
{
	//在散列表HT中查找植物学名等于key的元素
	//若找到，则返回散列表的单元标号，否则返回-1 
	int H0=H(key);
	if(HT.key[H0].sname=="")
		return -1;
	else if(HT.key[H0].sname==key)
		return H0;
	else
	{
		for(int i=1;i<m;i++)
		{
			int H1=(H0+i)%m;
			if(HT.key[H1].sname=="")
				return -1;
			else if(HT.key[H1].sname==key)
				return H1;
		}
		return -1;
	}
}
double ASL_HT(HashTable HT,int sumCmp)
{
	//返回基于开放地址法的散列查找的ASL
	//cout<<sumCmp<<" "<<HT.length<<endl; 
	return (double)sumCmp/HT.length;
} 

int main(){
	HashTable HT;
	InitHT(HT);
	string filename="plant.txt";
	int sumCmp=0;										//在插入的过程中统计比较次数，便于计算ASL 
	ReadFile(HT,sumCmp,filename);
	string sname;										//输入要查找的植物学名 
	getline(cin,sname);
	int flag=SearchHash(HT,sname);
	if(flag!=-1){
		cout<<"查找成功！"<<endl;
		cout<<"名称："<<HT.key[flag].name<<endl;
		cout<<"分布地：" ;
		for(int j=0;j<100;j++)
			if(HT.key[flag].place[j]!="")
				cout<<HT.key[flag].place[j]<<" ";
		cout<<endl; 
		cout<<"详情描述："<<HT.key[flag].detail<<endl;
		cout<<"平均查找长度ASL为："<<fixed<<setprecision(2)<<ASL_HT(HT,sumCmp)<<endl;
	}else{
		cout<<"查找失败！"<<endl;
	}
//	string s="asd";
//	while(s.length())
//	{
//	cout<<s.length()<<endl;
//	}
	return 0;
}


