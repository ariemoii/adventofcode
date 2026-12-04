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

vector<string> grid;

struct Point
{
  ll x, y;
  friend ostream &operator<<(ostream &out, const Point &p)
  {
    return out << "[ " << p.x << ' ' << p.y << " ]";
  }
};

Point addPoint(Point const &a, Point const &b)
{
  return {a.x + b.x, a.y + b.y};
}

Point subPoint(Point const &a, Point const &b)
{
  return {a.x - b.x, a.y - b.y};
}

Point turnVec90DegClockwise(Point const &a)
{
  return {a.y, -a.x};
}

bool inBounds(int i, int j)
{
  if (i < 0)
    return false;
  if (i >= grid[0].size())
    return false;
  if (j < 0)
    return false;
  if (j >= grid.size())
    return false;
  return true;
}

bool inBounds(Point const &a)
{
  if (a.x < 0)
    return false;
  if (a.x >= grid[0].size())
    return false;
  if (a.y < 0)
    return false;
  if (a.y >= grid.size())
    return false;
  return true;
}

bool inBoundsAndCorner(Point const &a)
{
  if (!inBounds(a))
    return false;
  return grid[a.x][a.y] == '#';
}

bool inBoundsAndCorner(int i, int j)
{
  if (!inBounds(i, j))
    return false;
  return grid[i][j] == '#';
}

int main()
{

  string line;
  while (getline(cin, line))
  {
    // grid.push_back("#############################################################################################################################################");
    grid.push_back(line);
  }

  ll total = 0;

  // check for no rotation squares
  for (int i = 0; i < grid.size(); i++)
  {
    for (int j = 0; j < grid[0].size(); j++)
    {
      // loop in row-major order

      // with rotation
      int diagI = i, diagJ = j;
      while (true)
      {
        diagI++;
        diagJ++;
        Point diagPoint = {diagI, diagJ};
        if (!inBounds(diagPoint))
          break;
        Point startPoint = {i, j};
        if (!inBoundsAndCorner(startPoint))
          continue;
        for (int k = i; k < grid.size(); k++)
        {
          // Loop over all squares in column diagJ, from row i
          // to row diagI
          Point topRight = {k, diagJ};
          Point vecSide = subPoint(topRight, startPoint);
          Point botRight = addPoint(turnVec90DegClockwise(vecSide), topRight);
          Point botLeft = addPoint(turnVec90DegClockwise(vecSide), startPoint);

          // cout << "comparing points " << startPoint << topRight << botLeft << botRight << endl;
          if (!inBounds(topRight) || !inBounds(botRight) || !inBounds(botLeft))
            break;
          if (inBoundsAndCorner(topRight) && inBoundsAndCorner(botRight) && inBoundsAndCorner(botLeft))
          {
            total++;
          }
        }
      }
    }
  }

  cout << total << endl;

  return 0;
}