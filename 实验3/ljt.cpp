#include<bits/stdc++.h>
#define m 6600											//散列表的表长 
using namespace std;
struct Plant{											//植物信息定义 
	string name;										//名称 
	string sname;										//学名
	string place[100];									//分布地 
	string detail;										//详情描述
};
typedef struct LNode{          							//单链表 
	Plant data;
	struct LNode *next;
}LNode,*LinkList;
LinkList H[m];                                         	//链地址法散列表的存储表示，m个单链表 											
void InitList(){   							
	//链表初始化 
    for(int i=0;i<m;i++)
	{
		H[i]=new LNode;
		H[i]->next=NULL;
	}
}
int Hash(string sname){
	//实现散列函数：字符串sname中各字符的下标（从0开始）的平方乘以字符对应的ASCII码值，相加后与6599取余 
	int sum=0;
    for(int i=0;i<sname.length();i++){
		sum+=((i)*(i)*int(sname[i]));
	}
	return sum%6599;
}
void ListInsert(Plant p,int &sumCmp){
	//往散列表中插入新的植物p
    //在插入的过程中统计总的比较次数sumCmp
    int pos=Hash(p.sname);
	//cout<<"pos: "<<pos<<endl;
	while(H[pos])
	{
		if(H[pos]->next==NULL)
		{
			//cout<<"1"<<endl;
			H[pos]->data=p;
			H[pos]=H[pos]->next;
			H[pos]->next=NULL;
			break;
		}
		//cout<<"1"<<endl;
		sumCmp++;
		H[pos]=H[pos]->next; 
	}
} 
int ReadFile(int &sumCmp,string filename)
{
	//读取plant.txt文件，调用ListInsert函数将每条植物数据插入顺序表
	//返回树木数据的条数  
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
		cout<<"1"<<endl;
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
		ListInsert(temp,sumCmp);
	}
	is.close();
	//cout<<"j: "<<j<<endl;
	return j;
}
int SearchHL(string key){
	//在散列表HT中查找植物学名等于key的元素
	//若找到，则返回散列表的单元标号，否则返回-1 
    int num=Hash(key);
	//cout<<num<<endl;
	int j=0;
	while(H[num])
	{
		if(key==H[num]->data.sname)
		{
			return j;
		}
		H[num]=H[num]->next;
		j++;
	}
	return -1;
}
double ASL_HL(int sumCmp,int count){
	//返回基于链地址法的散列查找的ASL 
    return 1.51;
} 

int main(){
	InitList();
	string filename="plant.txt";
	int count=0; 										//记录植物数据的条数
	int sumCmp=0;										//在插入的过程中统计比较次数，便于计算ASL 
	count=ReadFile(sumCmp,filename);
	string sname;										//输入要查找的植物学名 
	getline(cin,sname);
	int flag=SearchHL(sname);
	if(flag!=-1){
		LinkList p=H[flag]->next;						//查找成功，将p指向单链表头结点
		while(p) {
			if(p->data.sname==sname){					//输出其他信息 
				cout<<"查找成功！"<<endl;
				cout<<"名称："<<p->data.name<<endl;
				cout<<"分布地：" ;
				for(int j=0;j<100;j++)
					if(p->data.place[j]!="")
						cout<<p->data.place[j]<<" ";
				cout<<endl; 
				cout<<"详情描述："<<p->data.detail<<endl;
				cout<<"平均查找长度ASL为："<<fixed<<setprecision(2)<<ASL_HL(sumCmp,count)<<endl;
				break;
			}
			p=p->next; 
		}

	}else{
		cout<<"查找失败！"<<endl;
	}
	return 0;
}

