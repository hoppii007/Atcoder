#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/Math/mod_ll.cpp"

map<ll,modll> dp;

modll f(ll n){
	if(dp.count(n) == 0){
		dp[n] = 0;
		rep(i, 2, 7) if(n%i == 0) dp[n] += f(n/i);
		dp[n] /= 5;
	}
	return dp[n];
}

int main(){
	cinll(n);
	dp[1] = 1;
	cout << f(n) << endl;
	return 0;
}