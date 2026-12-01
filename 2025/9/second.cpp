#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ull unsigned ll
#define ld long double
#define pl pair<ll, ll>
#define pi pair<int, int>
#define vl vector<ll>
#define vi vector<int>
#define vb vector<bool>
#define vvi vector<vi>
#define vvl vector<vl>
#define vpl vector<pl>
#define vpi vector<pi>
#define vld vector<ld>
#define vvpi vector<vpi>
#define in(el, cont) (cont.find(el) != cont.end()) // sets/maps
#define all(x) x.begin(), x.end()
#define rep(i, a, b) for (int i = a; i < (b); ++i)
#define inf(T) numeric_limits<T>::max()

constexpr int INF = INT_MAX;
constexpr ll LLINF = LONG_LONG_MAX;

struct point {
  long long x, y;

  const bool operator<(point other) {
    if (x == other.x) {
      return y < other.y;
    }
    return x < other.x;
  }
};

vector<point> redBoxes;
ll furthestX;

vl areas;

void readBoxes() {
  int x, y;
  while (1) {
    if (!(cin >> x)) {
      break;
    }
    getchar();
    cin >> y;
    redBoxes.push_back({x, y});
  }
}

bool isInside(point p) {
  bool inside = false;
  int n = redBoxes.size();

  for (int i = 0, j = n - 1; i < n; j = i++) {
    point a = redBoxes[i];
    point b = redBoxes[j];

    ll cross = (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
    if (cross == 0 && min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) &&
        min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y)) {
      return true;
    }

    bool intersects =
        ((a.y > p.y) != (b.y > p.y)) &&
        (p.x < (b.x - a.x) * (p.y - a.y) / (double)(b.y - a.y) + a.x);

    if (intersects)
      inside = !inside;
  }

  return inside;
}

void printBoxes() {
  for (auto b : redBoxes) {
    cout << b.x << ' ' << b.y << endl;
  }
}

ll calcArea(point a, point b) {
  return (abs(a.x - b.x) + 1) * (abs(a.y - b.y) + 1);
}

void calcAllAreas() {
  rep(i, 0, redBoxes.size()) {
    rep(j, i + 1, redBoxes.size()) {
      point p1, p2, p3, p4;
      p1 = redBoxes[i];
      p2 = redBoxes[j];
      p3 = {p1.x, p2.y};
      p4 = {p2.x, p1.y};
      if (isInside(p3) && isInside(p4)) {
        areas.push_back(calcArea(p1, p2));
      }
    }
  }
}

int main() {
  readBoxes();
  calcAllAreas();

  furthestX = (*max_element(all(redBoxes))).x;

  cout << *max_element(all(areas)) << endl;
  return 0;
}