#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/tree/trie_tree.cpp"

int main(){
	cinll(n);
	cinvs(s, n);
	trie_tree t;
	rep(i, n) t.insert(s[i]);
	rep(i, n){
		t.erase(s[i]);
		cout << t.longest_common_prefix(s[i]) << '\n';
		t.insert(s[i]);
	}
	return 0;
}
