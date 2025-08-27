#include <iostream>
#include <string>
using namespace std;

double calc_pow(double x, int n){
    //采用递归算法计算x的n次方，n>=1.
    //返回计算结果
    if(n==1)
        return x;
    else
        return x*calc_pow(x,--n);
}
int main()
{
	double x;
	int n;
	cin >> x >> n;
	cout << to_string(calc_pow(x, n))<< endl;
	//cout << calc_pow(x, n) << endl;

	return 0;
}

