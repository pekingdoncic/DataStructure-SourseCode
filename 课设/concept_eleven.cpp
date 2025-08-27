#include "iostream"
#include<bits/stdc++.h>
#include <string>
#include<stdlib.h>
using namespace std;

#define MAXLEN 5000			//串的最大长度

struct Plant {
	//植物信息定义
	string name;										//植物名称
	string sname;										//学名
	string place[100];									//分布地
	string detail;										//详情描述
};


typedef struct LNode {
	Plant data;    	   //结点的数据域
	struct LNode *next; //指针域
} LNode, *LinkList;

void ReadFile(LinkList &L, string filename) {
	ifstream infile;
	infile.open(filename.c_str());
	LinkList r = L;
	string temline;
	while (getline(infile, temline)) {
		Plant temp;
		stringstream ss(temline);
		string s;
		int flag = 0;
		while (getline(ss, s, '#')) {
			if (flag == 0) temp.name = s;
			if (flag == 1) temp.sname = s;
			if (flag == 2) {
				stringstream ssplace(s);
				string place;
				int placenum = 0;
				while (getline(ssplace, place, '@')) {
					temp.place[placenum] = place;
					placenum++;
				}
			}
			if (flag == 3)temp.detail = s;
			flag++;
		}
		LinkList p;
		p = new LNode;
		p->data = temp;
		p->next = NULL;
		r->next = p;
		r = p;
	}
}

int Is_EngChar(char c) {
	//判断是否为英文字符，若是，则返回1，不是则返回0
	if ((c >= '0' && c <= '9') || ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) || c == '=' || c == '!' || c == '?' || c == '_' || c == '{' || c == '}' || c == ',' || c == ';' || c == '-' || c == '/' || c == '(' || c == ')' || c == ':' || c == '×' || c == '[' || c == ']' || c == '.' || c == 'I')
		return 1;

	else
		return 0;
}


void GetNext(string pattern[], int next[], int newlength) {
	//求模式串pattern的next函数值并存入数组next
	for (int i = 2, j = 0; i <= newlength; i++) {
		while (j && pattern[i] != pattern[j + 1])
			j = next[j];
		if (pattern[j + 1] == pattern[i])
			++j;
		next[i] = j;
	}
}

void GetChinese(string target, string ChiKey[], int *len) {
	//将汉字存储在数组里,包括了汉字输入法下的标点
	for (int i = 0; i < target.length(); i++) {
		if (Is_EngChar(target[i])) {
			ChiKey[++*len] = target[i];
		} else {
			ChiKey[++*len] = target[i];
			ChiKey[*len] += target[i + 1];
			i++;
		}
	}
}

int Index_KMP(string target[], string pattern[], int next[], int len1, int len2) {
	//KMP匹配算法,target为主串，pattern为子串
	//匹配成功返回主串中所含子串第一次出现的位置，否则返回-1
	//调用GetNext函数获取模式串的next数组
	for (int i = 1, j = 0; i <= len1; i++) {
		while (j > 0 && pattern[j + 1] != target[i])
			j = next[j];
		if (pattern[j + 1] == target[i])
			++j;
		if (j == len2) {
			return i - len2 + 1;
		}
	}
	return -1;
}

void SearchInfo(LinkList L, string keyword) {
	//调用调用Index_KMP函数进行关键信息查询
	LNode* tech;
	tech = L;
	while (tech->next) {
		string sq[5200], bac[5200];
		int next[5200];
		memset(next, 0, sizeof next);
		int len1 = 0, len2 = 0;
		GetChinese(keyword, bac, &len1);
		GetNext(bac, next, len1);
		GetChinese(tech->next->data.detail, sq, &len2);
		if (Index_KMP(sq, bac, next, len2, len1) >= 0) {
			cout << tech->next->data.name << endl;
		}
		tech = tech->next;
	}
	return ;
}



void InitList(LinkList &L) {
	//构造一个空的单链表L
	L = new LNode;
	L->next = NULL;
}

int main() {
	string keyword;
	cin >> keyword;
	LinkList L;
	InitList(L);
	string filename = "plant.txt";
	ReadFile(L, filename);
	int num = keyword.length();
	SearchInfo(L, keyword);
	return 0;
}
