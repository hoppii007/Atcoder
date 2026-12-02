#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）

int main(){
	cinll(n, m);
	cinvll(a, m);
	rep(i, m) a[i]--;
	// before[i] := 現状の前半スワップで、iが何になるか？
	// ibefore[i] := 現状の前半スワップで、もともとiだった奴はどこに行ったか？
	vll before(n);
	vll ibefore(n);
	rep(i, n) {
		before[i] = i;
		ibefore[before[i]] = i;
	}
	vll after(n);
	vll iafter(n);
	rep(i,n) {
		after[i] = i;
		iafter[after[i]] = i;
	}
	rep(i, 1, m) {
		swap(after[a[i]], after[a[i]+1]);
		iafter[after[a[i]]] = a[i];
		iafter[after[a[i]+1]] = a[i]+1;
	}
	cout << iafter[0]+1 << endl;
	rep(i, m-1){
		//cout << after << endl;
		// before に 辺 a[i] - a[i]+1 を追加
		swap(before[a[i]], before[a[i]+1]);
		ibefore[before[a[i]]] = a[i];
		ibefore[before[a[i]+1]] = a[i]+1;

		// after から辺 a[i+1] - a[i+1]+1 を削除
		// after がどうなるかというと、a[i+1]だった場所がa[i+1]+1になり、a[i+1]+1だった場所がa[i]になる
		swap(after[iafter[a[i+1]]], after[iafter[a[i+1]+1]]);
		swap(iafter[a[i+1]], iafter[a[i+1]+1]);
		//cout << "swap " << a[i+1] << " " << a[i+1]+1 << endl;
		cout << iafter[ibefore[0]]+1 << endl;
	}
	return 0;
}
