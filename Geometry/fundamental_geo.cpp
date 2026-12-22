// Pick's theorem: Area = I + B / 2 - 1 (lattice polygon).
// Euler's formula: V - E + F = C + 1 (including the outer face).
// Heron's formula: Area = sqrt(p * (p - a) * (p - b) * (p - c)), p = (a + b + c) / 2.
// Circumradius: R = a * b * c / (4 * Area).
// Inradius: r = Area / p.
// Euler's triangle formula: OI^2 = R^2 - 2 * R * r.

const double PI = acos(-1.0);
const double EPS = 1e-9;

template<class T> int sgn(T x) {return (x > 0) - (x < 0);}

/* POINT GEOMETRY */

template<class T>
struct Point {
    T x, y;
    Point(T x = 0, T y = 0) : x(x), y(y) {}

    bool operator < (Point other) const {
        if (x == other.x) return y < other.y;
        return x < other.x;
    }

    bool operator == (Point other) const {
        return (x == other.x && y == other.y);
    }

    Point operator + (Point other) const {
        return Point(x + other.x, y + other.y);
    }

    Point operator - (Point other) const {
        return Point(x - other.x, y - other.y);
    }

    Point operator * (T d) const {return Point(x * d, y * d);}

    T dot(Point p) const {return x * p.x + y * p.y;}
    T cross(Point p) const {return x * p.y - y * p.x;}
    T cross(Point a, Point b) const {
        return (a - *this).cross(b - *this);
    }

    T sqdist() const {return x * x + y * y;}
    double dist() const {return sqrt((double)sqdist());}

    Point<double> unit() const {
        double d = dist();
        return Point<double>(x / d, y / d);
    }

    Point perp() const {return Point(-y, x);}

    Point<double> rotate(double rad) const {
        return Point<double>(x * cos(rad) - y * sin(rad),
                            x * sin(rad) + y * cos(rad));
    }

    friend ostream& operator << (ostream &os, Point p) {
        return os << "(" << p.x << "," << p.y << ")";
    }
};

using P = Point<ll>;

// a -> b -> c (+1 = CCW, 0 = collinear, -1 = CW)
template<class T>
int ccw(Point<T> a, Point<T> b, Point<T> c) {
    return sgn(a.cross(b, c));
}

// Check if a, b, c are collinear
template<class T>
bool collinear(Point<T> a, Point<T> b, Point<T> c) {
    return a.cross(b, c) == 0;
}

// Check if p lies on segment a -> b
template<class T>
bool onSegment(Point<T> a, Point<T> b, Point<T> p) {
    return collinear(a, b, p) && (p - a).dot(p - b) <= 0;
}

// Angle in [0, pi]
template<class T>
double angle(Point<T> a, Point<T> b) {
    return atan2(abs((double)a.cross(b)), (double)a.dot(b));
}

// Directed angle in [-pi, pi]
template<class T>
double directedAngle(Point<T> a, Point<T> b) {
    return atan2((double)a.cross(b), (double)a.dot(b));
}

double degToRad(double deg) {return deg * PI / 180.0;}
double radToDeg(double rad) {return rad * 180.0 / PI;}

// Polar angle in [0, 2pi)
bool cmpPolar(P a, P b) {
    auto half = [&](P p) {return p.y < 0 || (p.y == 0 && p.x < 0);};
    if (half(a) != half(b)) return half(a) < half(b);
    if (a.cross(b) != 0) return a.cross(b) > 0;
    return a.sqdist() < b.sqdist();
}

/* LINE GEOMETRY */

template<class T>
struct Line {
    T a, b, c;

    Line(T a = 0, T b = 0, T c = 0) : a(a), b(b), c(c) {}

    // Line through A, B
    Line(Point<T> A, Point<T> B) {
        a = A.y - B.y;
        b = B.x - A.x;
        c = -a * A.x - b * A.y;
    }

    // Check if two lines are parallel
    bool parallel(Line other) const {
        return a * other.b == b * other.a;
    }

    // Intersection point, assumes not parallel
    Point<double> intersect(Line other) const {
        double d = (double)a * other.b - (double)other.a * b;
        return Point<double>(((double)b * other.c - (double)other.b * c) / d,
                             ((double)c * other.a - (double)other.c * a) / d);
    }

    // Distance from point to line
    double dist(Point<T> p) const {
        return abs((double)a * p.x + (double)b * p.y + c)
                / sqrt((double)a * a + (double)b * b);
    }

    // Distance between two lines
    double dist(Line other) const {
        if (!parallel(other)) return 0;

        double x = 0, y = 0;
        if (a != 0) x = -(double)c / a;
        else y = -(double)c / b;

        return abs((double)other.a * x + (double)other.b * y + other.c)
                / sqrt((double)other.a * other.a + (double)other.b * other.b);
    }

    // Projection of point onto line
    Point<double> projection(Point<T> p) const {
        double d = ((double)a * p.x + (double)b * p.y + c)
                    / ((double)a * a + (double)b * b);

        return Point<double>(p.x - a * d, p.y - b * d);
    }

    // Reflection of point across line
    Point<double> reflection(Point<T> p) const {
        Point<double> q = projection(p);
        return Point<double>(2 * q.x - p.x, 2 * q.y - p.y);
    }

    // Translate line by vector p
    Line translate(Point<T> p) const {
        return Line(a, b, c - a * p.x - b * p.y);
    }
};

// Midpoint of segment AB
template<class T>
Point<double> midpoint(Point<T> A, Point<T> B) {
    return Point<double>(((double)A.x + B.x) / 2,
                         ((double)A.y + B.y) / 2);
}

// Centroid of triangle ABC
template<class T>
Point<double> centroid(Point<T> A, Point<T> B, Point<T> C) {
    return Point<double>(((double)A.x + B.x + C.x) / 3,
                         ((double)A.y + B.y + C.y) / 3);
}

// Median from Y in triangle XYZ
template<class T>
Line<double> median(Point<T> X, Point<T> Y, Point<T> Z) {
    return Line<double>(Point<double>(Y.x, Y.y), midpoint(X, Z));
}

// Median length from Y in triangle XYZ
template<class T>
double medianLength(Point<T> X, Point<T> Y, Point<T> Z) {
    return (midpoint(X, Z) - Point<double>(Y.x, Y.y)).dist();
}

// Internal angle bisector of angle XYZ
template<class T>
Line<double> bisector(Point<T> X, Point<T> Y, Point<T> Z) {
    Point<double> a = (X - Y).unit(), b = (Z - Y).unit();
    Point<double> o(Y.x, Y.y);
    return Line<double>(o, o + a + b);
}

// External angle bisector of angle XYZ
template<class T>
Line<double> externalBisector(Point<T> X, Point<T> Y, Point<T> Z) {
    Point<double> a = (X - Y).unit(), b = (Z - Y).unit();
    Point<double> o(Y.x, Y.y);
    return Line<double>(o, o + a - b);
}

// Length of internal angle bisector from Y
template<class T>
double bisectorLength(Point<T> X, Point<T> Y, Point<T> Z) {
    double a = (X - Y).dist(), b = (Z - Y).dist();
    double c = (X - Z).dist();
    return sqrt(max(0.0, a * b * (1 - c * c / ((a + b) * (a + b)))));
}

// Check if two segments intersect
template<class T>
bool segmentIntersect(Point<T> a, Point<T> b, Point<T> c, Point<T> d) {
    int x = ccw(a, b, c), y = ccw(a, b, d);
    int z = ccw(c, d, a), t = ccw(c, d, b);

    if (x == 0 && onSegment(a, b, c)) return 1;
    if (y == 0 && onSegment(a, b, d)) return 1;
    if (z == 0 && onSegment(c, d, a)) return 1;
    if (t == 0 && onSegment(c, d, b)) return 1;

    return x * y < 0 && z * t < 0;
}

// Distance from point to segment
template<class T>
double distPointSegment(Point<T> p, Point<T> a, Point<T> b) {
    if (a == b) return (p - a).dist();
    if ((p - a).dot(b - a) <= 0) return (p - a).dist();
    if ((p - b).dot(a - b) <= 0) return (p - b).dist();
    return Line<T>(a, b).dist(p);
}

// Distance between two segments
template<class T>
double distSegmentSegment(Point<T> a, Point<T> b, Point<T> c, Point<T> d) {
    if (segmentIntersect(a, b, c, d)) return 0;

    return min({distPointSegment(a, c, d), distPointSegment(b, c, d),
                distPointSegment(c, a, b), distPointSegment(d, a, b)});
}

/* POLYGON GEOMETRY */

// Side of directed line a -> b
int side(P a, P b, P p) {
    return sgn(a.cross(b, p));
}

// Twice the area of polygon - O(n)
ll area(const vector<P> &p) {
    ll res = 0;
    int n = SZ(p);

    for (int i = 0; i < n; ++i)
        res += p[i].cross(p[(i + 1) % n]);

    return abs(res);
}

// Check if p is inside a general polygon - O(n)
bool inPolygon(P p, const vector<P> &poly, bool strict = 0) {
    int n = SZ(poly);
    double sum = 0;

    for (int i = 0; i < n; ++i) {
        P a = poly[i], b = poly[(i + 1) % n];
        if (onSegment(a, b, p)) return !strict;
        sum += directedAngle(a - p, b - p);
    }

    return abs(sum) > PI;
}

// Check if p is inside a CCW convex hull - O(log n)
bool inHull(P p, const vector<P> &hull, bool strict = 0) {
    int n = SZ(hull);
    if (n == 0) return 0;
    if (n == 1) return !strict && p == hull[0];
    if (n == 2) return !strict && onSegment(hull[0], hull[1], p);

    int x = side(hull[0], hull[1], p);
    int y = side(hull[0], hull[n - 1], p);

    if (x < 0 || y > 0) return 0;
    if (x == 0) return !strict && onSegment(hull[0], hull[1], p);
    if (y == 0) return !strict && onSegment(hull[0], hull[n - 1], p);

    int l = 1, r = n - 1;
    while (r - l > 1) {
        int mid = (l + r) / 2;
        if (side(hull[0], hull[mid], p) >= 0) l = mid;
        else r = mid;
    }

    int z = side(hull[l], hull[r], p);
    return strict ? z > 0 : z >= 0;
}

// CCW convex hull, remove collinear points on edges - O(n log n)
vector<P> convexHull(vector<P> pts) {
    sort(all(pts));
    pts.erase(unique(all(pts)), pts.end());
    if (SZ(pts) <= 1) return pts;

    vector<P> hull;

    for (P p : pts) {
        while (SZ(hull) >= 2 && hull[SZ(hull) - 2].cross(hull.back(), p) <= 0)
            hull.pop_back();
        hull.push_back(p);
    }

    int s = SZ(hull);
    for (int i = SZ(pts) - 2; i >= 0; --i) {
        while (SZ(hull) > s && hull[SZ(hull) - 2].cross(hull.back(), pts[i]) <= 0)
            hull.pop_back();
        hull.push_back(pts[i]);
    }

    hull.pop_back();
    return hull;
}

/* CIRCLE GEOMETRY */

struct Circle {
    Point<double> o;
    double r;

    Circle(Point<double> o = {0, 0}, double r = 0) : o(o), r(r) {}
};

// Point in circle
bool inCircle(Point<double> p, Circle c) {
    return (p - c.o).sqdist() <= c.r * c.r + EPS;
}

bool inCircle(P p, Circle c) {
    return inCircle(Point<double>(p.x, p.y), c);
}

// Circumcircle of ABC, assumes non-collinear
Circle circumcircle(P A, P B, P C) {
    double d = 2.0 * A.cross(B, C);
    double a = A.sqdist(), b = B.sqdist(), c = C.sqdist();

    Point<double> o(
        (a * (B.y - C.y) + b * (C.y - A.y) + c * (A.y - B.y)) / d,
        (a * (C.x - B.x) + b * (A.x - C.x) + c * (B.x - A.x)) / d
    );

    return {o, hypot(o.x - A.x, o.y - A.y)};
}

// Incircle of ABC, assumes non-collinear
Circle incircle(P A, P B, P C) {
    double a = (B - C).dist(), b = (C - A).dist(), c = (A - B).dist();

    Point<double> o((a * A.x + b * B.x + c * C.x) / (a + b + c),
                    (a * A.y + b * B.y + c * C.y) / (a + b + c));

    return {o, abs((double)A.cross(B, C)) / (a + b + c)};
}

// Line-circle intersection
template<class T>
vector<Point<double>> intersect(Line<T> l, Circle c) {
    Line<double> L(l.a, l.b, l.c);
    Point<double> p = L.projection(c.o);

    double d2 = (p - c.o).sqdist(), r2 = c.r * c.r;
    if (d2 > r2 + EPS) return {};
    if (abs(d2 - r2) <= EPS) return {p};

    double k = sqrt((r2 - d2) / ((double)l.a * l.a + (double)l.b * l.b));
    Point<double> v(-l.b * k, l.a * k);

    return {p + v, p - v};
}

// Circle-circle intersection, coincident circles return {}
vector<Point<double>> intersect(Circle a, Circle b) {
    Point<double> d = b.o - a.o;
    double D = d.dist();

    if (D < EPS) return {};
    if (D > a.r + b.r + EPS || D < abs(a.r - b.r) - EPS) return {};

    double x = (a.r * a.r - b.r * b.r + D * D) / (2 * D);
    double h2 = max(0.0, a.r * a.r - x * x);

    Point<double> p = a.o + d * (x / D);
    if (h2 <= EPS) return {p};

    Point<double> v = d.perp() * (sqrt(h2) / D);
    return {p + v, p - v};
}

// Tangents from point to circle
template<class T>
vector<Line<double>> tangent(Point<T> P, Circle c) {
    Point<double> p(P.x, P.y), d = p - c.o;
    double z = d.sqdist(), r2 = c.r * c.r;

    if (z < r2 - EPS) return {};

    if (abs(z - r2) <= EPS)
        return {Line<double>(d.x, d.y, -d.dot(p))};

    double h = c.r * sqrt(z - r2);

    Point<double> a = c.o + d * (r2 / z) + d.perp() * (h / z);
    Point<double> b = c.o + d * (r2 / z) - d.perp() * (h / z);

    return {Line<double>(p, a), Line<double>(p, b)};
}

// Common tangents
vector<Line<double>> tangent(Circle a, Circle b) {
    Point<double> d = b.o - a.o;
    double z = d.sqdist();

    vector<Line<double>> res;
    if (z < EPS) return res;

    for (int s : {-1, 1}) {
        double r = s * b.r - a.r, h2 = z - r * r;
        if (h2 < -EPS) continue;
        h2 = max(0.0, h2);

        for (int t : {-1, 1}) {
            Point<double> v = (d * r + d.perp() * (sqrt(h2) * t)) * (1.0 / z);
            res.emplace_back(v.x, v.y, a.r - v.dot(a.o));
            if (h2 == 0) break;
        }
    }

    return res;
}

// Intersection area of two circles
double intersectionArea(Circle a, Circle b) {
    double d = (a.o - b.o).dist();

    if (d >= a.r + b.r) return 0;
    if (d <= abs(a.r - b.r)) {
        double r = min(a.r, b.r);
        return PI * r * r;
    }

    double A = acos(clamp((a.r * a.r + d * d - b.r * b.r) / (2 * a.r * d), -1.0, 1.0));
    double B = acos(clamp((b.r * b.r + d * d - a.r * a.r) / (2 * b.r * d), -1.0, 1.0));

    double x = sqrt(max(0.0, (-d + a.r + b.r) * (d + a.r - b.r)
                            * (d - a.r + b.r) * (d + a.r + b.r)));

    return a.r * a.r * A + b.r * b.r * B - x / 2;
}

// Union area of two circles
double unionArea(Circle a, Circle b) {
    return PI * (a.r * a.r + b.r * b.r) - intersectionArea(a, b);
}

// Union area of circles - O(n^2 log n)
double unionArea(const vector<Circle> &c) {
    double ans = 0;
    int n = SZ(c);

    auto arc = [&](Circle C, double l, double r) {
        return (C.r * C.r * (r - l)
              + C.r * C.o.x * (sin(r) - sin(l))
              + C.r * C.o.y * (cos(l) - cos(r))) / 2;
    };

    for (int i = 0; i < n; ++i) {
        vector<pair<double, double>> seg;
        bool covered = 0;

        for (int j = 0; j < n; ++j) if (i != j) {
            Point<double> d = c[j].o - c[i].o;
            double D = d.dist();

            if (D < EPS && abs(c[i].r - c[j].r) < EPS) {
                if (j < i) covered = 1;
                continue;
            }

            if (D + c[i].r <= c[j].r + EPS) {
                covered = 1;
                break;
            }

            if (D >= c[i].r + c[j].r - EPS ||
                D + c[j].r <= c[i].r + EPS) continue;

            double a = atan2(d.y, d.x);
            double t = acos(clamp((c[i].r * c[i].r + D * D - c[j].r * c[j].r)
                                  / (2 * c[i].r * D), -1.0, 1.0));

            double l = a - t, r = a + t;

            while (l < 0) l += 2 * PI, r += 2 * PI;
            while (l >= 2 * PI) l -= 2 * PI, r -= 2 * PI;

            if (r <= 2 * PI) seg.push_back({l, r});
            else seg.push_back({l, 2 * PI}), seg.push_back({0, r - 2 * PI});
        }

        if (covered) continue;
        sort(all(seg));

        double lst = 0;
        for (auto [l, r] : seg) {
            if (l > lst) ans += arc(c[i], lst, l);
            lst = max(lst, r);
        }

        if (lst < 2 * PI) ans += arc(c[i], lst, 2 * PI);
    }

    return ans;
}

// Minimum enclosing circle - O(n) expected
Circle minimumEnclosingCircle(vector<P> p) {
    static mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    shuffle(all(p), rng);

    auto circle2 = [&](P a, P b) {
        Point<double> o = midpoint(a, b);
        return Circle(o, hypot(o.x - a.x, o.y - a.y));
    };

    auto circle3 = [&](P a, P b, P c) {
        if (a.cross(b, c) != 0) return circumcircle(a, b, c);

        Circle x = circle2(a, b), y = circle2(a, c), z = circle2(b, c);
        if (x.r >= y.r && x.r >= z.r) return x;
        return y.r >= z.r ? y : z;
    };

    if (p.empty()) return Circle();
    Circle c(Point<double>(p[0].x, p[0].y), 0);

    for (int i = 0; i < SZ(p); ++i) if (!inCircle(p[i], c)) {
        c = Circle(Point<double>(p[i].x, p[i].y), 0);

        for (int j = 0; j < i; ++j) if (!inCircle(p[j], c)) {
            c = circle2(p[i], p[j]);

            for (int k = 0; k < j; ++k) if (!inCircle(p[k], c))
                c = circle3(p[i], p[j], p[k]);
        }
    }

    return c;
}