#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/Math/random.cpp"
#include <numeric>

vll solve(ll n, ll k, vll a){
	vll b = a;
	sort(all(b));
	ll p = 0;
	rep(i, n){
		if((b[i]-p)*(n-i) <= k){
			k -= (b[i]-p)*(n-i);
			p += (b[i]-p);
		}
		else{
			//二分探索のジャッジ用のやつ
			auto nibutan_judge = [&](ll mid){
				return (n-i)*mid <= k;
			};
			ll ok = 0;
			ll ng = inf/(n-i);
			while(abs(ok-ng) > 1){
				ll mid = (ok+ng)/2;
				if(nibutan_judge(mid)) ok = mid;
				else ng = mid;
			}
			//cout << ok << " " << k << " " << p << endl;
			k -= (n-i)*ok;
			p += ok;
			rep(j, n){
				a[j] = max(0LL, a[j]-p);
				if(a[j] > 0 && k > 0) {
					a[j]--;
					k--;
				}
			}
			return a;
		}
	}
	vll ret;
	rep(i, n) ret.pb(0);
	return ret;
}

vll greedy(ll n, ll k, vll a){
	ll i = 0;
	while(k > 0){
		if(a[i] > 0){
			a[i]--;
			k--;
		}
		i = (i+1)%n;
	}
	return a;
}

int main(){
	cinll(n, k);
	cinvll(a, n);
	cout << solve(n,k,a) << endl;
	// rep(i,100){
	// 	ll n = randll(1,10);
	// 	vll a(n);
	// 	rep(i, n) a[i] = randll(0,10);
	// 	if(accumulate(all(a),0LL) == 0) continue;
	// 	ll k = randll(1, accumulate(all(a), 0LL)+1);
	// 	if(solve(n,k,a) != greedy(n,k,a)){	
	// 	cout << n << " " << k << endl;
	// 	cout << a << endl;
	// 		cout << "greedy:" << greedy(n,k,a) << endl;
	// 		cout << "solve :" << solve(n,k,a) << endl;
	// 	cout <<"---------------" << endl;
	// 	}
	// }
	return 0;
}