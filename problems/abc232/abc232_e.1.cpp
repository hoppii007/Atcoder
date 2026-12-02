#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/math/mod_ll.cpp"

int main(){
	cinll(h, w, k);
	cinll(x1, y1, x2, y2);
	vector<vector<modll>> dp(k+1, vector<modll>(4));
	if(x1 == x2 && y1 == y2) dp[0][2] = 1;
	else if(x1 == x2) dp[0][0] = 1;
	else if(y1 == y2) dp[0][1] = 1;
	else dp[0][3] = 1;
	rep(i, k){
		dp[i+1][0] += dp[i][0]*(w-2);
		dp[i+1][2] += dp[i][0];
		dp[i+1][3] += dp[i][0]*(h-1);
		
		dp[i+1][1] += dp[i][1]*(h-2);
		dp[i+1][2] += dp[i][1];
		dp[i+1][3] += dp[i][1]*(w-1);

		dp[i+1][0] += dp[i][2]*(w-1);
		dp[i+1][1] += dp[i][2]*(h-1);

		dp[i+1][0] += dp[i][3];
		dp[i+1][1] += dp[i][3];
		dp[i+1][3] += dp[i][3]*(h-2+w-2);
	}
	cout << dp[k][2] << endl;
	return 0;
}