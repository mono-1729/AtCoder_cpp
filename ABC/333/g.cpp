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


struct Rational {
    using i128 = __int128_t;
    ll num, den; 

private:
    static i128 abs128(i128 x) { return x < 0 ? -x : x; }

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

    static i128 floor_div(i128 a, i128 b) { 
        return a / b - (a % b < 0);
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
            throw std::overflow_error("Rational: overflow");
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

    static Rational from_decimal(const std::string& s) {
        if (s.empty()) throw std::invalid_argument("Rational: empty decimal");
        size_t i = 0;
        bool negative = false, dot = false, has_digit = false;
        if (s[i] == '+' || s[i] == '-') {
            negative = (s[i] == '-');
            ++i;
        }
        i128 n = 0, d = 1;
        for (; i < s.size(); ++i) {
            char ch = s[i];
            if (ch == '.' && !dot) {
                dot = true;
            } else if ('0' <= ch && ch <= '9') {
                has_digit = true;
                i128 tmp;
                if (__builtin_mul_overflow(n, (i128)10, &tmp) ||
                    __builtin_add_overflow(tmp, (i128)(ch - '0'), &n)) {
                    throw std::overflow_error("Rational: decimal overflow");
                }
                if (dot && __builtin_mul_overflow(d, (i128)10, &d)) {
                    throw std::overflow_error("Rational: decimal overflow");
                }
            } else {
                throw std::invalid_argument("Rational: invalid decimal");
            }
        }
        if (!has_digit) throw std::invalid_argument("Rational: invalid decimal");
        return make(negative ? -n : n, d);
    }

    std::vector<ll> continued_fraction() const {
        i128 n = num, d = den;
        std::vector<ll> a;
        while (d != 0) {
            i128 q = floor_div(n, d);
            a.push_back((ll)q);
            i128 rem = n - q * d; 
            n = d;
            d = rem;
        }
        return a;
    }

    static Rational from_continued_fraction(const std::vector<ll>& a) {
        if (a.empty()) throw std::invalid_argument("Rational: empty continued fraction");
        for (size_t i = 1; i < a.size(); ++i) {
            if (a[i] <= 0) throw std::invalid_argument("Rational: nonpositive continued-fraction term");
        }
        Rational r(a.back());
        for (size_t i = a.size() - 1; i > 0; --i) {
            r = Rational(a[i - 1]) + r.inv();
        }
        return r;
    }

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
    friend Rational abs(const Rational& x) { return make(abs128(x.num), x.den); }

    ll floor() const { return num / den - (num % den < 0); }
    ll ceil() const { return num / den + (num % den > 0); }
    long double to_ld() const { return (long double)num / den; }

    // xとyのうちrに近い方を返す
    friend Rational nearer(const Rational& r, const Rational& x, const Rational& y) {
        i128 dx = abs128((i128)r.num * x.den - (i128)x.num * r.den);
        i128 dy = abs128((i128)r.num * y.den - (i128)y.num * r.den);

        i128 qx = dx / x.den, qy = dy / y.den;
        if (qx != qy) return qx < qy ? x : y;

        i128 lhs = (dx % x.den) * (i128)y.den;
        i128 rhs = (dy % y.den) * (i128)x.den;
        if (lhs != rhs) return lhs < rhs ? x : y;
        return x < y ? x : y;
    }

    Rational limit_denominator(ll max_den) const {
        if (max_den <= 0) {
            throw std::invalid_argument("Rational: max_den must be positive");
        }
        if (den <= max_den) return *this;

        i128 n = num, d = den;
        i128 p0 = 0, q0 = 1;
        i128 p1 = 1, q1 = 0;
        while (true) {
            i128 a = floor_div(n, d);
            i128 q2 = q0 + a * q1;
            if (q2 > max_den) break;

            i128 p2 = p0 + a * p1;
            p0 = p1; q0 = q1;
            p1 = p2; q1 = q2;

            i128 rem = n - a * d;
            n = d;
            d = rem;
        }
        i128 k = ((i128)max_den - q0) / q1;
        Rational x = make(p0 + k * p1, q0 + k * q1);
        Rational y = make(p1, q1);
        return nearer(*this, x, y);
    }

    friend std::ostream& operator<<(std::ostream& os, const Rational& x) {
        os << x.num;
        if (x.den != 1) os << '/' << x.den;
        return os;
    }
};

int main() {
    string s; cin >> s;
    Rational p(1);
    rep(i,0,(ll)s.size()-2) p /= 10;
    s = s.substr(2,(ll)s.size()-2);
    {
        ll x = 0;
        for(auto c: s){
            x *= 10;
            x += c-'0';
        }
        p *= x;
    }
    ll n; cin >> n;

    if(p.den <= n){
        cout << p.num << " " << p.den << endl;
        return 0;
    }
    Rational l(0), r(1);
    ll f = 0;
    while(true){
        // cout << l.num << " " <<  l.den << " " << r.num << " " << r.den << endl;
        if(l.den+r.den > n) break;
        if(f){
            ll ng = 0, ok = (n-l.den)/r.den;
            if(Rational(l.num+r.num*ok,l.den+r.den*ok) < p){
                l = Rational(l.num+r.num*ok,l.den+r.den*ok);
                break;
            }
            while(ok-ng > 1){
                ll mid = (ok+ng)/2;
                Rational m(l.num+r.num*mid,l.den+r.den*mid);
                if(p < m) ok = mid;
                else ng = mid;
            }
            Rational nl(l.num+r.num*(ok-1),l.den+r.den*(ok-1));
            Rational nr(l.num+r.num*ok,l.den+r.den*ok);
            swap(l,nl);
            swap(r,nr);
        }else{
            ll ng = 0, ok = (n-r.den)/l.den;
            if(p < Rational(r.num+l.num*ok,r.den+l.den*ok)){
                r = Rational(r.num+l.num*ok,r.den+l.den*ok);
                break;
            }
            while(ok-ng > 1){
                ll mid = (ok+ng)/2;
                Rational m(r.num+l.num*mid,r.den+l.den*mid);
                if(m < p) ok = mid;
                else ng = mid;
            }
            Rational nr(r.num+l.num*(ok-1),r.den+l.den*(ok-1));
            Rational nl(r.num+l.num*ok,r.den+l.den*ok);
            swap(l,nl);
            swap(r,nr);
        }
        f = 1-f;
    }
    l = nearer(p,l,r);
    cout << l.num << " " << l.den << endl;
    return 0;
}