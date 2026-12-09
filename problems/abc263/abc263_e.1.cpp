#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/math/modll.cpp"
#include "library/tree/segment_tree.cpp"

modll op_sum(modll a, modll b){ return a + b; }
modll e_sum(){ return 0; }
using sum_monoid = monoid<modll, op_sum, e_sum>;

int main(){
	cinll(n);
	segtree<sum_monoid> dp(n+1);
	dp.change(n, 0);
	cinvll(a, n-1);
	mrep(i, n-1, 1){
		dp.change(i, (dp.get(i+1,i+a[i-1]+1)+a[i-1]+1)/a[i-1]);
	}
	cout << dp.get(1) << endl;
	return 0;
}