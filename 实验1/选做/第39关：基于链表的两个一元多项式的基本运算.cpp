#include <iostream>
#include <string>
using namespace std;
typedef struct LNode
{
	int coe;    //系数coe
	int exp;    //指数exp
	struct LNode* next;
}LNode, * LinkList;
void CreatePolynomial(LinkList& L, int n)
{//按指数exp从大到小存多项式
	L = new LNode;
	L->next = NULL;
	for (int i = 0; i < n; i++) {
		LinkList p =new LNode;
		cin >> p->coe >> p->exp;
		LinkList pre = L;
		LinkList q = L->next;
		while (q && p->exp < q->exp)
		{
			pre = q;
			q = q->next;
		}
		p->next = q;
		pre->next = p;
	}//按指数从大到小存多项式
}
void OutputPolynomial(LinkList L)
{//输出多项式
	if (!L || !L->next) cout << 0;
	LinkList p = L->next;     //p是多项式链表的工作指针,初始化为首元结点
	while (p)
	{
		if (p == L->next)     //p指向首元结点时，根据指数的情况输出多项式
		{
			if (p->exp != 0)
				cout << p->coe << "x^" << p->exp;
			else
				cout << p->coe;
		}
		else      //p指向其他结点时，根据系数的正负和指数的情况输出多项式
		{
			if (p->coe > 0) cout << "+";
			if (p->exp != 0)
				cout << p->coe << "x^" << p->exp;
			else
				cout << p->coe;
		}
		p = p->next;
	}
	cout << endl;
}
LinkList Add(LinkList LA, LinkList LB)
{//多项式的加法运算
	LinkList p1 = LA->next;
	LinkList p2 = LB->next;
	LinkList r = NULL;
	LinkList L3;
	CreatePolynomial(L3, 0);
	LinkList p3 = L3;
	while (p1 && p2)
	{
		if (p1->exp == p2->exp) {
			int sum = p1->coe + p2->coe;
			if (sum) {
				p1->coe = sum;
				p3->next = p1;
				p3 = p1;
				p1 = p1->next;
				p2 = p2->next; 
			}
			else {
				 p1 = p1->next;
				 p2 = p2->next;
			}
		}
		else if (p1->exp > p2->exp) 
		{
			p3->next = p1;
			p3 = p1;
			p1 = p1->next;
		}
		else 
		{
			p3->next = p2;
			p3 = p2;
			p2 = p2->next;
		}
		
	}
	p3->next = p1 ? p1 : p2;
	return L3;
}
void Minus(LinkList LA, LinkList LB)
{//多项式的减法
	LinkList p = LB->next;
	while (p)
	{
		p->coe *= -1;//取相反数
		p = p->next;
	}
	OutputPolynomial(Add(LA, LB));
}
void Mul(LinkList LA, LinkList LB)
{//多项式的乘法
	LinkList LC;    //目标多项式链表LC
	LinkList p1 = LA->next;
	LinkList p2 = LB->next;	
	CreatePolynomial(LC, 0);
	LinkList temp;//记中间结果
	CreatePolynomial(temp, 0);
	while (p1)
	{
		while (p2)
		{	
			LinkList t = new LNode;
			t->next = NULL;
			t->coe = p1->coe * p2->coe;
			t->exp = p1->exp + p2->exp;
			temp->next = t;
			LC = Add(LC, temp);
			p2 = p2->next;
		}		
		p2 = LB->next;
		p1 = p1->next;
	}
	OutputPolynomial(LC);
}
void Diff(LinkList L)
{//多项式的求导运算
	LinkList p = L->next;
	LinkList r = NULL;
	while (p)
	{
		p->coe *= p->exp;
		p->exp--;
		if (p->exp < 0) 
		{
			r = p;
			p = p->next;
			delete r;
		}
		else 
		{
			p = p->next;
		}
	}
	OutputPolynomial(L);
}
void Opt(LinkList& LA, LinkList& LB, string s)
{//依据字符选择多项式的加法、减法、乘法和求导运算
	if (s == "+") OutputPolynomial(Add(LA, LB));
	if (s == "-") Minus(LA, LB);
	if (s == "*") Mul(LA, LB);
	if (s == "'")
	{
		Diff(LA);
		Diff(LB);
	}
}
int main()
{
    int n;    //总计有n组数据
    cin>>n;
    while(n--)
    {
        int a,b;
        cin>>a>>b;
        LinkList LA,LB;
        CreatePolynomial(LA,a);
        CreatePolynomial(LB,b);
        string s;
        cin>>s;
        Opt(LA,LB,s);
    }
    return 0;
}




