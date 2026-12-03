#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）

struct S{
	ll r, c, a;
};

//trueだったら第1引数が手前に来る
//p1 < p2として作ると昇順になる
//p2 < p1として作ると降順になる

//sort(all(v), compf);みたいに使ってね
bool compf(const S &p1,const S &p2) {
	return p1.a > p2.a;
}

int main(){
	cinll(h, w, n);
	vector<S> ps(n);
	rep(i, n) {
		cin >> ps[i].r >> ps[i].c >> ps[i].a;
		ps[i].r--;
		ps[i].c--;
	}
	map<pll,ll> idx;
	rep(i, n) idx[{ps[i].r, ps[i].c}] = i;
	sort(all(ps), compf);



	// 今の高さより高い山だけを使って、その行から行ける最大とか、その列から行ける最大とか
	vll dph(h,-inf);
	vll dpw(w,-inf);
	// 更新がある場合は高さが変わるタイミングで更新
	map<ll,ll> ndph, ndpw;
	// 前回までの高さ
	ll pa = inf;
	vll ans(n);
	rep(i, n){
		auto& [r,c,a] = ps[i];
		//cout << " : " << r << " " << c << " " << a << endl;
		if(pa != a){
			for(auto& [ci, cv]: ndph) dph[ci] = cv;
			for(auto& [ci, cv]: ndpw) dpw[ci] = cv;
			pa = a;
			ndph.clear();
			ndpw.clear();
		}
		ll now = max({0LL, dph[r]+1, dpw[c]+1});
		chmax(ndph[r], now);
		chmax(ndpw[c], now);
		ans[idx[{r,c}]] = now;
	}
	cout << ans << endl;
	return 0;
}