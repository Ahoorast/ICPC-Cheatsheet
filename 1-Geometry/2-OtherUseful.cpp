double cross(PT a, PT b) { return a^b; }
double dot(PT a, PT b) { return a*b; }
// line ab with line cd, must not be parallel
PT ComputeLineIntersection (PT a, PT b, PT c, PT d){
  b=b-a, d=d-c;
  return a + b*(cross(c-a,d)/cross(b,d));
}
// compute distance between point (x,y,z) and plane ax+by+cz=d
double DistancePointPlane (double x, double y, double z,
                           double a, double b, double c, double d){
  return fabs(a*x+b*y+c*z-d)/sqrt(a*a+b*b+c*c);
}
// determine if two lines are parallel or collinear
bool LinesParallel (PT a, PT b, PT c, PT d){
  return fabs(cross(b-a,c-d)) < EPS;
}
bool LinesCollinear (PT a, PT b, PT c, PT d){
  return LinesParallel(a,b,c,d) && fabs(cross(a-c,d-c)) < EPS;
}
// determine if line segment from a to b intersects with
// line segment from c to d
bool SegmentsIntersect (PT a, PT b, PT c, PT d){
  if (max(a.x,b.x) < min(c.x,d.x) || max(c.x,d.x) < min(a.x,b.x)) return false;
  if (max(a.y,b.y) < min(c.y,d.y) || max(c.y,d.y) < min(a.y,b.y)) return false;
  if (cross(d-a,b-a) * cross(c-a,b-a) > 0) return false;
  if (cross(a-c,d-c) * cross(b-c,d-c) > 0) return false;
  return true;
}

// compute center of circle given three points
PT ComputeCircleCenter (PT a, PT b, PT c){
  b=(a+b)/2;
  c=(a+c)/2;
  return ComputeLineIntersection (b,b+RotateCW90(a-b),
                                  c,c+RotateCW90(a-c));
}
// determine if point is in a possibly non-convex polygon
// (by William Randolph Franklin); returns 1 for strictly
// interior points, 0 for strictly exterior points, and
// 0 or 1 for the remaining points
// note that it is possible to convert this into an *exact*
// test using integer arithmetic by taking care of the
// division appropriately (making sure to deal with signs
// properly) and then by writing exact tests for checking
// point on polygon boundary
bool PointInPolygon (const vector<PT> &p, PT q){
  bool c = 0;
  for (int i = 0; i < p.size(); i++){
    int j = (i+1)%p.size();
    if ((p[i].y <= q.y && q.y < p[j].y ||
      p[j].y <= q.y && q.y < p[i].y) &&
      q.x < p[i].x + (p[j].x - p[i].x) * (q.y - p[i].y) / (p[j].y - p[i].y))
      c = !c;
  }
  return c;
}
// determine if point is on the boundary of a polygon
bool PointOnPolygon (const vector<PT> &p, PT q){
  for (int i = 0; i < p.size(); i++)
    if (distSegment(q, LN(p[i], p[(i+1)%p.size()])) < EPS)
      return true;
  return false;
}

// compute intersection of line through points a and b with
// circle centered at c with radius r > 0
vector<PT> CircleLineIntersection (PT a, PT b, PT c, double r){
  vector<PT> ret;
  PT d = b-a;
  double D = cross(a-c,b-c);
  double e = r*r*dot(d,d)-D*D;
  if (e < 0) return ret;
  e = sqrt(e);
  ret.push_back (c+PT(D*d.y+(d.y>=0?1:-1)*d.x*e,-D*d.x+fabs(d.y)*e)/dot(d,d));
  if (e > 0)
    ret.push_back (c+PT(D*d.y-(d.y>=0?1:-1)*d.x*e,-D*d.x-fabs(d.y)*e)/dot(d,d));
  return ret;
}
// compute intersection of circle centered at a with radius r
// with circle centered at b with radius R
vector<PT> CircleCircleIntersection (PT a, PT b, double r, double R){
  vector<PT> ret;
  double d = dist(a,b);
  if (d > r+R || d+min(r,R) < max(r,R)) return ret;
  double x = (d*d-R*R+r*r)/(2*d);
  double y = sqrt(r*r-x*x);
  PT v = (b-a)/d;
  ret.push_back (a+v*x + RotateCCW90(v)*y);
  if (y > 0)
    ret.push_back (a+v*x - RotateCCW90(v)*y);
  return ret;
}

// This code computes the area or centroid of a (possibly nonconvex)
// polygon, assuming that the coordinates are listed in a clockwise or
// counterclockwise fashion. Note that the centroid is often known as
// the "center of gravity" or "center of mass".
double ComputeSignedArea(const vector<PT> &p) {
  double area = 0;
  for(int i = 0; i < p.size(); i++) {
    int j = (i+1) % p.size();
    area += p[i].x*p[j].y - p[j].x*p[i].y;
  }
  return area / 2.0;
}

double ComputeArea(const vector<PT> &p) {
  return fabs(ComputeSignedArea(p));
}

PT ComputeCentroid(const vector<PT> &p) {
  PT c(0,0);
  double scale = 6.0 * ComputeSignedArea(p);
  for (int i = 0; i < p.size(); i++){
    int j = (i+1) % p.size();
    c = c + (p[i]+p[j])*(p[i].x*p[j].y - p[j].x*p[i].y);
  }
  return c / scale;
}

//From "You Know Izad?" team cheat sheet
Where c = cos (theta), s = sin(theta), t = 1-cos(theta), and <X,Y,Z> is the unit vector representing the arbitary axis
1. Left handed about arbitrary axis:
	tX^2+c		tXY-sZ		tXZ+sY	0
	tXY+sZ		tY^2+c		tYZ-sX	0
	tXZ-sY		tYZ+sX		tZ^2+c	0
	0		0		0	1

2. Right handed about arbitrary axis:
	tX^2+c		tXY+sZ		tXZ-sY	0
	tXY-sZ		tY^2+c		tYZ+sX	0
	tXZ+sY		tYZ-sX		tZ^2+c	0
	0		0		0	1

3. About X Axis
	1	0	0	0
	0	c	-s	0
	0	s	c	0
	0	0	0	1


4. About Y Axis
	c	0	s	0
	0	1	0	0
	-s	0	c	0
	0	0	0	1

5. About Z Axis
	c	-s	0	0
	s	c	0	0
	0	0	1	0
	0	0	0	1
