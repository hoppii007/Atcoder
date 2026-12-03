#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/math/modll.cpp"

int main(){
	cinll(n,p);
	vector<modll> dp(n+1);
	dp[0] = 0;
	dp[1] = 1;
	rep(i, 2, n+1) dp[i] = modll(p)/100*dp[i-2]+modll(100-p)/100*dp[i-1]+1;
	cout << dp[n] << endl;
	return 0;
}