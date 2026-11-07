// https://github.com/mono-1729/AtCoder_cpp/blob/main/library/math/%E6%9C%89%E7%90%86%E6%95%B0.cpp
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