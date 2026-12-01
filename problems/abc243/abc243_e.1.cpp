#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/Graph/dijkstra.cpp"

struct Edge{
    ll u, v, c;
};
//trueだったら第1引数が手前に来る
//p1 < p2として作ると昇順になる
//p2 < p1として作ると降順になる

//sort(all(v), compf);みたいに使ってね
bool compf(const Edge &p1,const Edge &p2) {
    return p1.c < p2.c;
}


int main(){
    cinll(n, m);
    vvpll nexts(n);
    vector<Edge> edges;
    rep(i, m){
        cinll(u, v, c);
        u--; v--;
        edges.pb(Edge(u,v,c));
    }
    sort(all(edges), compf);
    ll cnt = 0;
    rep(i, edges.size()){
        auto [u,v,c] = edges[i];
        vll d = dijkstra(nexts, {u});
        if(d[v] > c) {
            nexts[u].pb({c, v});
            nexts[v].pb({c, u});
            cnt++;
        }
    }
    cout << m - cnt << endl;
    return 0;
}