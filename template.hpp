// 競プロ用テンプレート。main.cpp の先頭で #include "template.hpp" して使う。
// scripts/build.py がプリコンパイル済みヘッダ（template.hpp.gch）を自動生成するので、編集してもビルド時に反映される。
#include<bits/stdc++.h>
#include <cassert>  // g++ 16 以降は bits/stdc++.h に含まれないため
#include <numeric>
//入力系
#define cinll(...) ll __VA_ARGS__; input(__VA_ARGS__);
#define cinint(...) int __VA_ARGS__; input(__VA_ARGS__);
#define cinstr(...) string __VA_ARGS__; input(__VA_ARGS__);
#define cinchar(...) char __VA_ARGS__; input(__VA_ARGS__);
#define cindouble(...) double __VA_ARGS__; input(__VA_ARGS__);
#define cinvll(a,n) vll a(n); rep(i,n) cin>>a[i];
#define cinvvll(a,n,m) vvll a(n,vll(m)); rep(i,n) rep(j,m) cin>>a[i][j];
#define cinvs(a,n) vs a(n); rep(i,n) cin>>a[i];
#define cinvpll(a,n) vpll a(n); rep(i,n) cin>>a[i].fst>>a[i].snd;
// グラフの入力。1-indexed の辺 m 本を読み、次の 3 つを宣言して作る（すべて 0-indexed）
//   cing_ud_uw … 無向・重みなし（各行 "u v"）    cing_d_uw … 有向・重みなし
//   cing_ud_w  … 無向・重みあり（各行 "u v c"）  cing_d_w  … 有向・重みあり
//   g     … 隣接リスト。重みなし: vvll（g[u] = {v, …}）／重みあり: vvpll（g[u] = {{c, v}, …}。dijkstra などと同じ形）
//   edges … 入力 i 行目の辺。重みなし: vpll（edges[i] = {u, v}）／重みあり: vector<tuple<ll,ll,ll>>（edges[i] = {u, v, c}）
//   eidx  … map<pll,ll>。eidx[{u, v}] = 辺番号 i（入力順、0 始まり）。無向は {v, u} でも引ける
// @note 多重辺があると eidx は後の辺で上書きされる（edges には全部残る）
#define cing_ud_uw(g,edges,eidx,n,m) vvll g(n); vpll edges(m); map<pll,ll> eidx; rep(i,m){ ll u_, v_; cin>>u_>>v_; u_--; v_--; g[u_].pb(v_); g[v_].pb(u_); edges[i] = {u_, v_}; eidx[{u_, v_}] = i; eidx[{v_, u_}] = i; }
#define cing_d_uw(g,edges,eidx,n,m) vvll g(n); vpll edges(m); map<pll,ll> eidx; rep(i,m){ ll u_, v_; cin>>u_>>v_; u_--; v_--; g[u_].pb(v_); edges[i] = {u_, v_}; eidx[{u_, v_}] = i; }
#define cing_ud_w(g,edges,eidx,n,m) vvpll g(n); vector<tuple<ll,ll,ll>> edges(m); map<pll,ll> eidx; rep(i,m){ ll u_, v_, c_; cin>>u_>>v_>>c_; u_--; v_--; g[u_].pb({c_, v_}); g[v_].pb({c_, u_}); edges[i] = {u_, v_, c_}; eidx[{u_, v_}] = i; eidx[{v_, u_}] = i; }
#define cing_d_w(g,edges,eidx,n,m) vvpll g(n); vector<tuple<ll,ll,ll>> edges(m); map<pll,ll> eidx; rep(i,m){ ll u_, v_, c_; cin>>u_>>v_>>c_; u_--; v_--; g[u_].pb({c_, v_}); edges[i] = {u_, v_, c_}; eidx[{u_, v_}] = i; }
//繰り返し系
#define rep1(n) for(ll i=0;i<n;i++)
#define rep2(i,n) for(ll i=0;i<n;i++)
#define rep3(i,a,n) for(ll i=a;i<n;i++)
#define rep4(i,a,n,b) for(ll i=a;i<n;i+=b)
#define overload4(a,b,c,d,e,...) e
#define rep(...) overload4(__VA_ARGS__,rep4,rep3,rep2,rep1)(__VA_ARGS__)
#define mrep1(n) for(ll i=n;i>=0;i--)
#define mrep2(i,n) for(ll i=n;i>=0;i--)
#define mrep3(i,n,a) for(ll i=n;i>=a;i--)
#define mrep4(i,n,a,b) for(ll i=n;i>=a;i-=b)
#define mrep(...) overload4(__VA_ARGS__,mrep4,mrep3,mrep2,mrep1)(__VA_ARGS__)
//iterator系
#define all(a) a.begin(),a.end()
#define rall(a) a.rbegin(),a.rend()
//vector系
#define pb push_back
//書くのが長いやつ
#define fst first
#define snd second
using namespace std;
//型系
using ll = long long;
using vll = vector<ll>;
using vvll = vector<vll>;
using vb = vector<bool>;
using vvb = vector<vb>;
using vd = vector<double>;
using vvd = vector<vd>;
using vc = vector<char>;
using vvc = vector<vc>;
using vs = vector<string>;
using pll = pair<long long,long long>;
using pi = pair<int,int>;
using pd = pair<double,double>;
using sll = set<long long>;
using vsll = vector<sll>;
using vpll = vector<pll>;
using vpi = vector<pi>;
using vpd = vector<pd>;
using vvpll  = vector<vpll>;

const ll mod = 998244353LL;
// const ll mod = 1000000007LL;
// const ll mod = 10007;
const ll inf = 1300100100100100100LL;
// const ll inf = 1001001001LL;
const double PI=3.1415926535897932384626433832795028841971;

//入力
template<class... T>
void input(T&... a){
    (cin >> ... >> a);
}
//便利関数
template<typename T> bool chmax(T &a, T b){ if(a < b) {a = b; return true;} return false; }
template<typename T> bool chmin(T &a, T b){ if(a > b) {a = b; return true;} return false; }

//配列表示用
template <typename T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& vec) { 
    rep(i,vec.size()) os << vec[i] << (i==(ll)vec.size()-1?"":" ");
    return os;
}
// pair 表示用
template <typename T, typename S>
std::ostream& operator<<(std::ostream& os, const std::pair<T,S>& p) { 
    os << p.fst << " " << p.snd;
    return os;
}

// 以下のコードを利用する可能性があります
// https://github.com/hoppii007/Atcoder

