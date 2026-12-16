#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/math/modll.cpp"

ll d(ll k){
	return to_string(k).size();
}
int main(){
	cinll(n, p);
	modll::mod = p;
	vector<vector<modll>> dp(n+1, vector<modll>(n+1));
	dp[0][0] = 1;
	rep(i, 1, n+1) rep(j, n+1){
		rep(k, 1, i) if(j-(1+d(k)) >= 0) dp[i][j] += 25*dp[i-k][j-(1+d(k))];
		if(j-(1+d(i)) >= 0) dp[i][j] += 26*(dp[0][j-(1+d(i))]);
	}
	modll ans = 0;
	rep(i, n) ans += dp[n][i];
	cout << ans << endl;
	return 0;
}