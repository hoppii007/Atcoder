#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/math/modll.cpp"

int main(){
	cinll(n, m);
	vector<modll> dp(n+1);
	dp[1] = m;
	rep(i, 2, n+1) dp[i] = dp[i-1]*(m-1);
	vector<vector<modll>> dp2(n-2+1, vector<modll>(2));
	rep(i, 1, dp2.size()){
		if(i == 1){
			dp2[i][0] = m-1;
			dp2[i][1] = 0;
		}
		else{
			dp2[i][0] = dp2[i-1][1]*(m-1)+dp2[i-1][0]*(m-2);
			dp2[i][1] = dp2[i-1][0];
		}
	}
	cout << dp[n] - m*dp2[n-2][0] << endl;
	return 0;
}