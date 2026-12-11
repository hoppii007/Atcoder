#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）

int main(){
	cinll(n);
	cinvll(a, n);
	vll f(n, 0);
	rep(i, 1, n){
		// 長さ i の時の作業量の合計を求める
		rep(j, i){
			f[i] += a[min(j, i-j-1)];
		}
	}

	vll dp(n, 0);
	rep(i, 1, n){
		rep(j, i) chmax(dp[i], dp[j]+f[i-(j+1)]);
	}

	ll ans = -inf;
	rep(i, n){
		chmax(ans, dp[i]+f[n-i-1]);
	}
	cout << ans << endl;
	
	return 0;
}