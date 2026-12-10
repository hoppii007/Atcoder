#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）

int main(){
	cinll(n);
	vector<long double> dp(n+1);
	rep(i, 1, n+1){
		rep(j, 1, 7) dp[i] += max(dp[i-1], (long double)j);
		dp[i] /= 6;
	}
	// 小数を精度15桁で出力
	cout << fixed << setprecision(15) << dp[n] << endl;
	return 0;
}