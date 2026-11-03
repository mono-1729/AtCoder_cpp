https://github.com/mono-1729/AtCoder_cpp/blob/main/library/math/%E6%9C%89%E7%90%86%E6%95%B0.cpp
struct Rational {
    using ll = long long;
    using i128 = __int128_t;

    ll num, den;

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
        if (d == 0)
            throw std::domain_error("Rational: zero denominator");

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
    Rational(ll n = 0, ll d = 1) {
        set(n, d);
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
        return make((i128)a.num * b.num,
                    (i128)a.den * b.den);
    }

    friend Rational operator/(const Rational& a, const Rational& b) {
        return make((i128)a.num * b.den,
                    (i128)a.den * b.num);
    }

    Rational operator+() const { return *this; }
    Rational operator-() const { return make(-(i128)num, den); }

    Rational& operator+=(const Rational& r) {
        return *this = *this + r;
    }
    Rational& operator-=(const Rational& r) {
        return *this = *this - r;
    }
    Rational& operator*=(const Rational& r) {
        return *this = *this * r;
    }
    Rational& operator/=(const Rational& r) {
        return *this = *this / r;
    }

    friend bool operator==(const Rational& a, const Rational& b) {
        return a.num == b.num && a.den == b.den;
    }
    friend bool operator!=(const Rational& a, const Rational& b) {
        return !(a == b);
    }
    friend bool operator<(const Rational& a, const Rational& b) {
        return (i128)a.num * b.den < (i128)b.num * a.den;
    }
    friend bool operator>(const Rational& a, const Rational& b) {
        return b < a;
    }
    friend bool operator<=(const Rational& a, const Rational& b) {
        return !(b < a);
    }
    friend bool operator>=(const Rational& a, const Rational& b) {
        return !(a < b);
    }

    Rational inv() const {
        return make(den, num);
    }

    friend Rational abs(const Rational& x) {
        return make(abs128(x.num), x.den);
    }

    ll floor() const {
        return num / den - (num % den < 0);
    }

    ll ceil() const {
        return num / den + (num % den > 0);
    }

    long double to_ld() const {
        return (long double)num / den;
    }

    friend std::ostream& operator<<(std::ostream& os, const Rational& x) {
        os << x.num;
        if (x.den != 1) os << '/' << x.den;
        return os;
    }
};