#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）

int main(){
	cinll(n, k);
	cinvll(p, n);
	rep(i, n) p[i]--;
	// {場にあるカード番号、そこの山の枚数}
	set<pll> s;
	// そのカードが誰の上に積んだか？
	vll child(n, -1);
	vll ans(n, -1);
	rep(i, n){
		//cout << "card: " << p[i] << endl;
		auto it = s.lower_bound({p[i],-inf});
		if(it == s.end()){
			//cout << "new!" << endl;
			if(k == 1){
				ans[p[i]] = i+1;
			}
			else{
				s.insert({p[i], 1});
			}
		}
		else{
			//cout << "put:" << (*it) << endl;
			ll num = (*it).snd+1;
			child[p[i]] = (*it).fst;
			s.erase(it);
			if(num == k) {
				//cout << "delete!" << endl;
				ll c = p[i];
				while(c != -1){
					//cout << c << endl;
					ans[c] = i+1;
					c = child[c];
				}
			}
			else{
				s.insert({p[i], num});
			}
		}
	}
	cout << ans << endl;
	return 0;
}