#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#include <bits/stdc++.h>
#include <stdlib.h>
#include <atcoder/all>
using namespace atcoder;
using namespace std;
#define rep(i, a, n) for(ll i = a; i < n; i++)
#define rrep(i, a, n) for(ll i = a; i >= n; i--)
#define inr(l, x, r) (l <= x && x < r)
#define ll long long
#define ld long double
#define pii pair<int, int>
#define pll pair<ll, ll>
#define all(x) (x).begin(), (x).end()
//constexpr ll MOD = 1000000007;
constexpr ll MOD = 998244353;
constexpr int IINF = 1001001001;
constexpr ll INF = 1LL<<60;
template<class t,class u> void chmax(t&a,u b){if(a<b)a=b;}
template<class t,class u> void chmin(t&a,u b){if(b<a)a=b;}

using mint = modint998244353;

ll gcd(ll a, ll b){
    if(b == 0) return a;
    if(a%b == 0){
      return b;
    }else{
      return gcd(b, a%b);
    }
}

ll lcm(ll a, ll b){
    return a*b / gcd(a, b);
}

ll powMod(ll x, ll n, ll mod) {
    if (n == 0) return 1 % mod;
    ll val = powMod(x, n / 2, mod);
    val *= val;
    val %= mod;
    if (n % 2 == 1) val *= x;
    return val % mod;
}

// 整数座標用の幾何ライブラリ。
// 座標・点の和・差・スカラー倍は long long の範囲内であることを前提とする。
// 内積・外積・面積の2倍は __int128 で計算する。
namespace integer_geometry {
using i128 = __int128_t;

struct Point {
    ll x = 0, y = 0;

    Point& operator+=(Point p) { x += p.x; y += p.y; return *this; }
    Point& operator-=(Point p) { x -= p.x; y -= p.y; return *this; }
    Point& operator*=(ll k) { x *= k; y *= k; return *this; }

    friend Point operator+(Point a, Point b) { return a += b; }
    friend Point operator-(Point a, Point b) { return a -= b; }
    friend Point operator-(Point a) { return Point{-a.x, -a.y}; }
    friend Point operator*(Point a, ll k) { return a *= k; }
    friend Point operator*(ll k, Point a) { return a *= k; }

    friend bool operator==(Point a, Point b) {
        return a.x == b.x && a.y == b.y;
    }
    friend bool operator!=(Point a, Point b) { return !(a == b); }
    friend bool operator<(Point a, Point b) {
        return a.x == b.x ? a.y < b.y : a.x < b.x;
    }
};
using Polygon = std::vector<Point>;

inline std::istream& operator>>(std::istream& is, Point& p) {
    return is >> p.x >> p.y;
}
inline std::ostream& operator<<(std::ostream& os, Point p) {
    return os << p.x << ' ' << p.y;
}

inline i128 dot(Point a, Point b) {
    return (i128)a.x * b.x + (i128)a.y * b.y;
}
inline i128 cross(Point a, Point b) {
    return (i128)a.x * b.y - (i128)a.y * b.x;
}
inline i128 cross(Point o, Point a, Point b) {
    return cross(a - o, b - o);
}
inline i128 norm2(Point p) { return dot(p, p); }
inline i128 dist2(Point a, Point b) { return norm2(a - b); }

// 3点の向き: 反時計回り=1、時計回り=-1、一直線=0
inline int orientation(Point a, Point b, Point c) {
    i128 t = cross(a, b, c);
    return (t > 0) - (t < 0);
}

// 実数幾何の ccw と同じ5値判定
// +1: 反時計回り、-1: 時計回り、+2: c-a-b、-2: a-b-c、0: a-c-b
inline int ccw(Point a, Point b, Point c) {
    Point ab = b - a, ac = c - a;
    i128 t = cross(ab, ac);
    if (t > 0) return 1;
    if (t < 0) return -1;
    if (dot(ab, ac) < 0) return 2;
    if (norm2(ab) < norm2(ac)) return -2;
    return 0;
}

inline bool on_segment(Point a, Point b, Point p) {
    return orientation(a, b, p) == 0 &&
           std::min(a.x, b.x) <= p.x && p.x <= std::max(a.x, b.x) &&
           std::min(a.y, b.y) <= p.y && p.y <= std::max(a.y, b.y);
}
inline bool segments_intersect(Point a, Point b, Point c, Point d) {
    int x = orientation(a, b, c), y = orientation(a, b, d);
    int z = orientation(c, d, a), w = orientation(c, d, b);
    if (x == 0 && on_segment(a, b, c)) return true;
    if (y == 0 && on_segment(a, b, d)) return true;
    if (z == 0 && on_segment(c, d, a)) return true;
    if (w == 0 && on_segment(c, d, b)) return true;
    return x * y < 0 && z * w < 0;
}

// 凸包: CCW順、先頭の重複なし、一直線上の中間点は除去。
// 1点/2点/全点が一直線のケースにも対応。 O(N log N)
inline Polygon convex_hull(Polygon ps) {
    std::sort(ps.begin(), ps.end());
    ps.erase(std::unique(ps.begin(), ps.end()), ps.end());
    if (ps.size() <= 2) return ps;

    Polygon lower, upper;
    for (Point p : ps) {
        while (lower.size() >= 2 &&
               cross(lower[lower.size()-2], lower.back(), p) <= 0)
            lower.pop_back();
        lower.push_back(p);
    }
    for (int i = (int)ps.size()-1; i >= 0; --i) {
        Point p = ps[i];
        while (upper.size() >= 2 &&
               cross(upper[upper.size()-2], upper.back(), p) <= 0)
            upper.pop_back();
        upper.push_back(p);
    }
    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}

// 頂点が周回順に並んだ多角形の符号付き面積の2倍
inline i128 signed_polygon_area2(const Polygon& ps) {
    i128 s = 0;
    for (int i = 0, n = (int)ps.size(); i < n; ++i)
        s += cross(ps[i], ps[(i+1)%n]);
    return s;
}
inline i128 polygon_area2(const Polygon& ps) {
    i128 s = signed_polygon_area2(ps);
    return s < 0 ? -s : s;
}

// 角度を [0, 2π) としたときの比較（浮動小数点を使わない）
inline int angle_compare(Point a, Point b) {
    auto half = [](Point p) {
        return p.y > 0 || (p.y == 0 && p.x > 0);
    };
    if (half(a) != half(b)) return half(a) ? -1 : 1;
    i128 c = cross(a, b);
    return (c < 0) - (c > 0);
}

// k*A + l*B のミンコフスキー和
// A, B は convex_hull の結果（CCW順の凸多角形）。1点/2点でも可。
// 余分な共線点が残ることがある。 O(|A|+|B|)
inline Polygon minkowski_sum(Polygon a, Polygon b, ll k = 1, ll l = 1) {
    if (a.empty() || b.empty()) return {};
    if (k == 0) a = {{0, 0}};
    else for (Point& p : a) p *= k;
    if (l == 0) b = {{0, 0}};
    else for (Point& p : b) p *= l;

    auto bottom = [](Point x, Point y) {
        return x.y == y.y ? x.x < y.x : x.y < y.y;
    };
    std::rotate(a.begin(), std::min_element(a.begin(), a.end(), bottom), a.end());
    std::rotate(b.begin(), std::min_element(b.begin(), b.end(), bottom), b.end());

    int n = (int)a.size(), m = (int)b.size();
    if (n == 1) {
        for (Point& p : b) p += a[0];
        return b;
    }
    if (m == 1) {
        for (Point& p : a) p += b[0];
        return a;
    }

    Polygon res;
    res.reserve(n + m);
    Point cur = a[0] + b[0];
    int i = 0, j = 0;
    while (i < n || j < m) {
        res.push_back(cur);
        if (i == n) cur += b[(j+1)%m] - b[j], ++j;
        else if (j == m) cur += a[(i+1)%n] - a[i], ++i;
        else {
            Point da = a[(i+1)%n] - a[i];
            Point db = b[(j+1)%m] - b[j];
            int c = angle_compare(da, db);
            if (c <= 0) cur += da, ++i;
            if (c >= 0) cur += db, ++j;
        }
    }
    return res;
}
}
using namespace integer_geometry;

vector<Point> points, candidates;

ll n, p, q;

Polygon solve(int l, int r) {
    if (r - l == 1) return {points[l]};
    int m = (l + r) / 2;
    Polygon a = solve(l, m), b = solve(m, r);
    Polygon sum = minkowski_sum(a, b, q, p);
    candidates.insert(candidates.end(), sum.begin(), sum.end());
    a.insert(a.end(), b.begin(), b.end());
    return convex_hull(std::move(a));
}

int main() {
    cin >> n >> p >> q;
    points.resize(n);
    for(Point& pt : points) cin >> pt;
    solve(0, n);
    Polygon h = convex_hull(move(candidates));
    ll numerator = (ll)polygon_area2(h); 
    ll denominator = 2 * (p + q) * (p + q);
    ll g = std::gcd(numerator, denominator);
    cout << numerator / g << ' ' << denominator / g << endl;
    return 0;
}