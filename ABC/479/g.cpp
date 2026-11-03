#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")
#include <bits/stdc++.h>
#include <atcoder/all>

#include <iostream>
#include <limits>
#include <stdexcept>

struct Rational {
    using ll = long long;
    using i128 = __int128_t;

    ll num, den;  // num / den, always den > 0 and reduced

private:
    static i128 abs128(i128 x) {
        return x < 0 ? -x : x;
    }

    static i128 gcd128(i128 a, i128 b) {
        a = abs128(a);
        b = abs128(b);
        while (b != 0) {
            i128 r = a % b;
            a = b;
            b = r;
        }
        return a;
    }

    void set(i128 n, i128 d) {
        if (d == 0) throw std::domain_error("Rational: zero denominator");
        if (d < 0) n = -n, d = -d;
        i128 g = gcd128(n, d);
        n /= g;
        d /= g;
        if (n < (i128)std::numeric_limits<ll>::min() ||
            n > (i128)std::numeric_limits<ll>::max() ||
            d > (i128)std::numeric_limits<ll>::max()) {
            throw std::overflow_error("Rational: result does not fit in long long");
        }
        num = (ll)n;
        den = (ll)d;
    }

    static Rational make(i128 n, i128 d) {
        Rational r;
        r.set(n, d);
        return r;
    }

public:
    Rational(ll n = 0, ll d = 1) { set(n, d); }

    friend Rational operator+(const Rational& a, const Rational& b) {
        return make((i128)a.num * b.den + (i128)b.num * a.den,
                    (i128)a.den * b.den);
    }
    friend Rational operator-(const Rational& a, const Rational& b) {
        return make((i128)a.num * b.den - (i128)b.num * a.den,
                    (i128)a.den * b.den);
    }
    friend Rational operator*(const Rational& a, const Rational& b) {
        return make((i128)a.num * b.num, (i128)a.den * b.den);
    }
    friend Rational operator/(const Rational& a, const Rational& b) {
        return make((i128)a.num * b.den, (i128)a.den * b.num);
    }
    Rational operator+() const { return *this; }
    Rational operator-() const { return make(-(i128)num, den); }

    Rational& operator+=(const Rational& r) { return *this = *this + r; }
    Rational& operator-=(const Rational& r) { return *this = *this - r; }
    Rational& operator*=(const Rational& r) { return *this = *this * r; }
    Rational& operator/=(const Rational& r) { return *this = *this / r; }

    friend bool operator==(const Rational& a, const Rational& b) {
        return a.num == b.num && a.den == b.den;
    }
    friend bool operator!=(const Rational& a, const Rational& b) { return !(a == b); }
    friend bool operator<(const Rational& a, const Rational& b) {
        return (i128)a.num * b.den < (i128)b.num * a.den;
    }
    friend bool operator>(const Rational& a, const Rational& b) { return b < a; }
    friend bool operator<=(const Rational& a, const Rational& b) { return !(b < a); }
    friend bool operator>=(const Rational& a, const Rational& b) { return !(a < b); }

    Rational inv() const { return make(den, num); }
    friend Rational abs(const Rational& x) {
        return make(abs128(x.num), x.den);
    }

    ll floor() const { return num / den - (num % den < 0); }
    ll ceil() const { return num / den + (num % den > 0); }
    long double to_ld() const { return (long double)num / den; }

    friend std::ostream& operator<<(std::ostream& os, const Rational& x) {
        os << x.num;
        if (x.den != 1) os << '/' << x.den;
        return os;
    }
};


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
constexpr ll MOD = 998244353;
constexpr int IINF = 1001001001;
constexpr ll INF = 1LL<<60;
template<class t,class u> void chmax(t&a,u b){if(a<b)a=b;}
template<class t,class u> void chmin(t&a,u b){if(b<a)a=b;}
using mint = modint998244353;

int main() {
    ll n; cin >> n;
    vector<ll> a(n), b(n);
    rep(i,0,n) cin >> a[i];
    rep(i,0,n) cin >> b[i];
    Rational ans(INF);
    auto calc = [&](Rational x) -> void {
        if(abs(x) > Rational(1)) return;
        Rational sum(0);
        rep(i,0,n){
            Rational p = abs(x*a[i]-b[i]);
            sum += p;
        }
        chmin(ans,sum);
    };
    rep(_,0,2){
        calc(Rational(-1));
        calc(Rational(1));
        vector<pair<Rational,ll>> v;
        ll total = 0;
        rep(i,0,n){
            total += abs(a[i]);
            if(a[i] == 0) continue;
            v.push_back({Rational(b[i],a[i]),abs(a[i])});
        }
        sort(all(v));
        ll last = 0;
        for(auto [x,y]: v){
            if((last+y)*2 >= total){
                calc(x);
                break;
            }
            last += y;
        }
        swap(a,b);
    }
    cout << ans.num << " " << ans.den << endl;
    return 0;
}
