#include<bits/stdc++.h>
double INF = 1e100;
double EPS = 1e-7;
struct PT {
 double x, y;
 PT(double a=0, double b=0) {x=a, y=b;}
 PT (const PT &p) : x(p.x), y(p.y){}
 PT operator- (const PT &p) const{ return PT(x-p.x,y-p.y); }
 PT operator+ (const PT &p) const{ return PT(x+p.x,y+p.y); }
 PT operator* (double c) const{ return PT(x*c,y*c); }
 PT operator/ (double c) const{ return PT(x/c,y/c); }
 void operator += (const PT &p) { *this = *this + p; }
 double operator* (const PT &p) const { return x * p.x + y * p.y; }
 double operator^ (const PT &p) const { return x*p.y-y*p.x; }
 bool operator== (const PT &p) const { return x==p.x && y==p.y; }
 bool operator!= (const PT &p) const {return !(*this==p); }
 bool operator< (const PT &p) const { return x<p.x || (x==p.x && y<p.y); }
 bool operator> (const PT &p) const { return p<*this; }
 double cast() { return x+y; }
};

double ccw(PT x, PT y) { return x ^ y; }
double ccw(PT x, PT y, PT org) { return ccw(x - org, y - org); }


PT abs(PT p) { return PT(p.x*p.x, p.y*p.y); }

double norm(PT p) {
    PT abp = abs(p);
    return sqrt(abp.x+abp.y);
}

double dist(PT p1, PT p2) { return norm(p1-p2); }
PT dist2(PT p1, PT p2) { return abs(p1-p2); }
PT bisector(PT p1, PT p2) { return p1*norm(p2)+p2*norm(p1); }

PT RotateCCW90 (PT p){ return PT(-p.y,p.x); }
PT RotateCW90 (PT p){ return PT(p.y,-p.x); }
PT RotateCCW (PT p, double t){
 return PT(p.x*cos(t)-p.y*sin(t),
 p.x*sin(t)+p.y*cos(t));
}
PT rotate(PT p, double angle, PT org) {
  return org + RotateCCW(p - org, angle);
}

// ccw it will be negative
double angle(PT point) { return atan2(point.y, point.x); }
double angle(PT p1, PT p2) { return atan2(p1 ^ p2, p1 * p2); }
double angle(PT p1, PT p2, PT org) {
  return angle(p1 - org, p2 - org) ;
}

struct LN {
 PT a, ab;
 LN(PT x = PT(), PT y = PT(), bool twoPoints=true) {
  if (twoPoints) { a=x, ab=y-x; }
  else { a=x, ab=y; }
 }
 PT b() { return a+ab;}
 operator bool() { return ab!=PT(); }
};

bool onLine(PT p, LN line) {
 if (!line)
   return p==line.a;
 return ((p-line.a)^line.ab)==0;
}

bool onSegment(PT p, LN seg) {
 if (!seg) return p==seg.a;
 auto vecta=seg.a-p,vectb=seg.b()-p;
 return (vecta^vectb)==0&&(vecta*vectb)<=0;
}

double distLine(PT p, LN l) {
 if (!l) return dist(p, l.a);
 return fabs((p-l.a)^l.ab)/norm(l.ab);
}

double distSegment(PT p, LN seg) {
 if (((p-seg.a)*seg.ab)<=0) return dist(p,seg.a);
 if (((p-seg.b())*seg.ab)>=0) return dist(p,seg.b());
 return distLine(p, seg);
}

void projection(PT p, LN l, PT &res) {
    res = l.a;
    if (l) res+=l.ab*((p-l.a)*l.ab)/abs(l.ab).cast();
}

void reflection(PT point, LN line, PT &res) {
  projection(point, line, res);
  res = res * 2. - point;
}

void closest(PT p, LN seg, PT &res) {
    if (((p - seg.a) * seg.ab) <= 0) res = seg.a;
    else if (((p - seg.b()) * seg.ab) >= 0) res = seg.b();
    else projection(p, seg, res);
}

double intersect(LN x, LN y) {
 double sur = (y.a - x.a) ^ y.ab;
 double ma = x.ab ^ y.ab; 
 double i = (double)(sur) / (double)(ma);
 // x.a + x.ab * i;
 return ((double)(x.ab.x) * i) + (double)(x.a.x); 
}

template <class F>
struct AngleCompare {
  const PT origin;
  const bool zero;

  AngleCompare(PT origin = PT())
    : origin(origin), zero(origin == PT()) {}

  bool operator () (const PT lhs, const PT rhs) const {
    return zero ? ccw(lhs, rhs) < 0 : ccw(lhs, rhs, origin) < 0;
  }
};

template <class Iterator, class F>
void sortByAngle(Iterator first, Iterator last, PT origin) {
  first = partition(first, last, [&origin](const decltype(*first)& point) {
    return point == origin; });
  auto pivot = partition(first, last, [&origin](const decltype(*first)& point) {
    return point > origin; });
  AngleCompare<F> acmp(origin);
  sort(first, pivot, acmp);
  sort(pivot, last, acmp);
}
