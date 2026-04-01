#include<iostream>
#include<stack>
using namespace std;
int cmp(char op) {
	if (op == '%')return 3;
	else if (op == '*' || op == '/')return 2;
	else if (op == '+' || op == '-')return 1;
	else return 0;
}
void compute(stack<int>& nums, stack<char>& ops, int& sign) {
	int v1 = nums.top(); nums.pop();
	int v2 = nums.top(); nums.pop();
	char op = ops.top(); ops.pop();
	if (op == '+')nums.push(v1 + v2);
	else if (op == '-')nums.push(v2 - v1);
	else if (op == '*')nums.push(v2 * v1);
	else if (op == '/') {
		if (v1 == 0) {
			sign = 0;
			nums.push(0);
		}
		else nums.push(v2 / v1);
	}
	else if (op == '%') {
		if (v1 == 0) {
			sign = 0;
			nums.push(0);
		}
		else nums.push(v2 % v1);
	}

}
void solve() {
	int sign = 1;
	stack<int>nums;
	stack<char>ops;
	string a;
	cin >> a;
	int len = a.size();
	for (int i = 0; i < len; i++) {
		int val = 0, temp_num = 0;
		if (isdigit(a[i])) {
			while (isdigit(a[i])) {
				temp_num = temp_num * 10 + (int)(a[i] - '0');
				i++;
			}
			i--;
			nums.push(temp_num);
		}
		else {
			if (a[i] == '(')ops.push(a[i]);
			else if (a[i] == ')') {
				while (ops.top() != '(') {
					compute(nums, ops, sign);
				}
				ops.pop();
			}
			else {
				while (!ops.empty() && cmp(a[i]) <= cmp(ops.top())) {
					compute(nums, ops, sign);
				}
				ops.push(a[i]);
			}
		}
	}
	while (!ops.empty()) {
		compute(nums, ops, sign);
	}
	if (sign == 0)cout << "NaN" << endl;
	else cout << nums.top() << endl;;
}
int main() {
	int N;
	cin >> N;
	for (int i = 0; i < N; i++) {
		solve();
	}
	return 0;
}