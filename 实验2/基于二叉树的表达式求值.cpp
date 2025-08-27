 #include<iostream>
#define MAXSIZE 100
using namespace std;
typedef struct BiTNode
{//二叉树的双链表存储表示
	double data;          //结点数据域
	bool ischaracter;      //判断结点是否为字符
	struct BiTNode *lchild,*rchild;    //左右孩子指针
}BiTNode,*BiTree;
typedef struct
{//字符栈的存储结构
	char *base;     //栈底指针
	char *top;       //栈顶指针
	int stacksize;   //栈可用的最大容量
}SqStack1;
typedef struct
{//结点栈的存储结构
	BiTree *base;
	BiTree *top;
	int stacksize;
}SqStack2;
/*void InitStack1(SqStack1 &s)
{//字符栈的初始化
	s.base=new char [MAXSIZE];
	if(!s.base)
		return;
	s.top=s.base;
	s.stacksize=MAXSIZE; 
}
void InitStack2(SqStack2 &s)
{//结点栈的初始化
		s.base=new BiTree[MAXSIZE];
	if(!s.base) 
		return ;
	s.top=s.base;
	s.stacksize=MAXSIZE;
}
void Push1(SqStack1 &s,char ch)
{//字符入栈操作
	if(s.top-s.base==s.stacksize)
	return ;
	*s.top=ch;
	s.top++;
}
void Push2(SqStack2 &s,BiTree t)
{//结点入栈操作
	if(s.top-s.base==s.stacksize)
	return ;
	*s.top=t;
	s.top++;
}
void Pop1(SqStack1 &s,char &ch)
{//字符出栈操作
	if(s.base==s.top)
		return ;
	else
	{
	s.top--;
	ch=*s.top;
	}
}
void Pop2(SqStack2 &s,BiTree &t)
{//结点出栈操作
	if(s.top==s.base)
		return ;
	else
	{
	s.top--;
	t=*s.top;
	}
}
char GetTop(SqStack1 s)
{//取字符栈的栈顶元素
	if(s.top!=s.base)
		return *(s.top-1);		
}
bool EmptyStack(SqStack1 s)
{//栈的判空操作
	if(s.top==s.base)
		return true;
	else
		return false;
}
char Precede(char a,char b)
{//判断符号的优先级
		int i,j;
        char p[7][7]={  // +   -   *   /   (   )   = 
		             {'>','>','<','<','<','>','>'},  
                     {'>','>','<','<','<','>','>'},  
                     {'>','>','>','>','<','>','>'},  
                     {'>','>','>','>','<','>','>'},  
                     {'<','<','<','<','<','=','0'},  
                     {'>','>','>','>','0','>','>'},  
                     {'<','<','<','<','<','0','='}
					 }; 
                
    switch(a)
	{
    	case '+': i=0; break;  
        case '-': i=1; break;  
        case '*': i=2; break;  
        case '/': i=3; break;  
        case '(': i=4; break;  
        case ')': i=5; break;
        case '=': i=6; break;
	}
    switch(b){
    	case '+': j=0; break;  
        case '-': j=1; break;  
        case '*': j=2; break;  
        case '/': j=3; break;  
        case '(': j=4; break;  
        case ')': j=5; break;
        case '=': j=6; break;
    }
    return(p[i][j]);
}
double Operate(double a,char ch,double b)
{//运算操作，返回相应的数值结果
	 if(ch=='+')
    	return b+a;
    else if(ch=='-')
    	return b-a;
    else if(ch=='*')
    	return b*a;
    else if(ch=='/')
    	return b/a;
    else
		return 0;
}
bool IsCharacter(char ch)
{//判断ch是否为+、-、*、/、(、)、= 这类的字符，是则返回true
	if(ch=='+'||ch=='-'||ch=='*'||ch=='/'||ch=='#'||ch=='('||ch==')'||ch=='['||ch==']')
        return true;
    else
        return false;
}
double InOrder(BiTree T)
{//中序遍历二叉树并求表达式的值
	double lvalue = 0, rvalue = 0;
    if (T->lchild == NULL && T->rchild ==NULL)
        return T->data - '0';
    lvalue = InOrder(T->lchild);
    rvalue = InOrder(T->rchild);
    return Operate(lvalue, T->data, rvalue);
}
void CreateExpTree(BiTree &T, BiTree a, BiTree b, char c) 
{
    T = new BiTNode();
    T->data = c;
    T->lchild = a;
    T->rchild = b;
}
void CreateBT(char ch[],BiTree &t,SqStack1 optr,SqStack2 expt)
{//创建二叉树
    int i = 0;
    char theta;
    char x;
    BiTree a = 0, b = 0;
    Push1(optr, '=');
    while (ch[i] != '=' || GetTop(optr) != '=') {
//        BiTree t;
        if (!IsCharacter(ch[i])) {
            CreateExpTree(t, NULL, NULL, ch[i]);
            Push2(expt, t);
            i++;
        } else {
            switch (Precede(GetTop(optr), ch[i])) {
                case '<':
                    Push1(optr, ch[i]);
                    i++;
                    break;
                case '>':
                    Pop1(optr, theta);
                    Pop2(expt, b);
                    Pop2(expt, a);
                    CreateExpTree(t, a, b, theta);
                    Push2(expt, t);
                    break;
                case '=':
                    Pop1(optr, x);
                    i++;
                    break;
            }
        }
    }
} */
void InitStack1(SqStack1 &s)
{//字符栈的初始化
	s.base=new char [MAXSIZE];
	if(!s.base)
		return;
	s.top=s.base;
	s.stacksize=MAXSIZE; 
}
void InitStack2(SqStack2 &s)
{//结点栈的初始化
		s.base=new BiTree[MAXSIZE];
	if(!s.base) 
		return ;
	s.top=s.base;
	s.stacksize=MAXSIZE;
}
void Push1(SqStack1 &s,char ch)
{//字符入栈操作
	if(s.top-s.base==s.stacksize)
	return ;
	*s.top=ch;
	s.top++;
}
void Push2(SqStack2 &s,BiTree t)
{//结点入栈操作
	if(s.top-s.base==s.stacksize)
	return ;
	*s.top=t;
	s.top++;
}
void Pop1(SqStack1 &s,char &ch)
{//字符出栈操作
	if(s.base==s.top)
		return ;
	else
	{
	s.top--;
	ch=*s.top;
	}
}
void Pop2(SqStack2 &s,BiTree &t)
{//结点出栈操作
	if(s.top==s.base)
		return ;
	else
	{
	s.top--;
	t=*s.top;
	}
}
char GetTop(SqStack1 s)
{//取字符栈的栈顶元素
	if(s.top!=s.base)
		return *(s.top-1);		
}
bool EmptyStack(SqStack1 s)
{//栈的判空操作
	if(s.top==s.base)
		return true;
	else
		return false;
}

char Precede(char a, char b) {//判断符号的优先级
    int i,j;
        char p[7][7]={  // +   -   *   /   (   )   = 
		             {'>','>','<','<','<','>','>'},  
                     {'>','>','<','<','<','>','>'},  
                     {'>','>','>','>','<','>','>'},  
                     {'>','>','>','>','<','>','>'},  
                     {'<','<','<','<','<','=','0'},  
                     {'>','>','>','>','0','>','>'},  
                     {'<','<','<','<','<','0','='}
					 }; 
                
    switch(a)
	{
    	case '+': i=0; break;  
        case '-': i=1; break;  
        case '*': i=2; break;  
        case '/': i=3; break;  
        case '(': i=4; break;  
        case ')': i=5; break;
        case '=': i=6; break;
	}
    switch(b){
    	case '+': j=0; break;  
        case '-': j=1; break;  
        case '*': j=2; break;  
        case '/': j=3; break;  
        case '(': j=4; break;  
        case ')': j=5; break;
        case '=': j=6; break;
    }
    return(p[i][j]);
}

double Operate(double a, char ch, double b) {//运算操作，返回相应的数值结果
     if(ch=='+')
    	return b+a;
    else if(ch=='-')
    	return b-a;
    else if(ch=='*')
    	return b*a;
    else if(ch=='/')
    	return b/a;
    else
		return 0;
}

bool IsCharacter(char ch) {//判断ch是否为+、-、*、/、(、)、= 这类的字符，是则返回true
    if(ch=='+'||ch=='-'||ch=='*'||ch=='/'||ch=='='||ch=='('||ch==')'||ch=='#'||ch=='['||ch==']')
        return true;
    else
        return false;
}

double InOrder(BiTree T) {//中序遍历二叉树并求表达式的值
    double lvalue = 0, rvalue = 0;
    if (T->lchild == NULL && T->rchild == NULL)
        return T->data - '0';
    lvalue = InOrder(T->lchild);
    rvalue = InOrder(T->rchild);
    return Operate(lvalue, T->data, rvalue);
}

void CreateExpTree(BiTree &T, BiTree a, BiTree b, char c) {
    T = new BiTNode();
    T->data = c;
    T->lchild = a;
    T->rchild = b;
}

void CreateBT(char ch[], BiTree &t, SqStack1 optr, SqStack2 expt) {//创建二叉树
    int i = 0;
    char theta;
    char x;
    BiTree a = 0, b = 0;
    Push1(optr, '=');
    while (ch[i] != '=' || GetTop(optr) != '=') {
//        BiTree t;
        if (!IsCharacter(ch[i])) {
            CreateExpTree(t, NULL, NULL, ch[i]);
            Push2(expt, t);
            i++;
        } else {
            switch (Precede(GetTop(optr), ch[i])) {
                case '<':
                    Push1(optr, ch[i]);
                    i++;
                    break;
                case '>':
                    Pop1(optr, theta);
                    Pop2(expt, b);
                    Pop2(expt, a);
                    CreateExpTree(t, a, b, theta);
                    Push2(expt, t);
                    break;
                case '=':
                    Pop1(optr, x);
                    i++;
                    break;
            }
        }
    }
}
int main()
{
	char ch[MAXSIZE];
	while(cin>>ch)
	{
		if(ch[0]=='=') break;
		BiTree t;
		SqStack1 optr;      //运算符栈optr
		SqStack2 expt;        //数字栈expt
		InitStack1(optr);     //初始化栈
		InitStack2(expt);     //初始化栈
		Push1(optr,'=');    //先在运算符栈底放入一个'='
		CreateBT(ch,t,optr,expt);       //创建二叉树
		double answer=InOrder(t);
		cout<<answer<<endl;
	}
	return 0;
}
/*2*(2+5)=
1+2=
=*/

