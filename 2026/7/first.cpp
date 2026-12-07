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

enum class WHATIS
{
  AT,
  FROM,
  BETWEEN,
};

struct Location
{
  int x = -1;
  int y = -1;
  string ID;
  string between1;
  string between2;
  string fromID;
  WHATIS type;
};

unordered_map<string, Location> allLocs;

void readInput()
{
  Location loc;
  cin >> loc.ID;
  string helpstring;
  cin >> helpstring;
  getchar();
  char c = getchar();
  if (c == '+' || c == '-')
  {
    // loc.ID is from something
    cin.putback(c);
    int x, y;
    cin >> x;
    getchar();
    cin >> y;
    cin >> helpstring;
    cin >> loc.fromID;
    loc.x = x;
    loc.y = y;
    loc.type = WHATIS::FROM;
    allLocs[loc.ID] = loc;
    return;
  }
  if (c == 'a')
  {
    cin >> helpstring;
    int x, y;
    cin >> x;
    cin.get();
    cin >> y;
    loc.x = x;
    loc.y = y;
    loc.type = WHATIS::AT;
    allLocs[loc.ID] = loc;
    return;
  }
  cin >> helpstring;
  cin >> loc.between1 >> helpstring >> loc.between2;
  loc.type = WHATIS::BETWEEN;
  allLocs[loc.ID] = loc;
}

// forward dec
pl solve(Location &loc);

pl solveFrom(Location &loc)
{
  pl coordsFromID = solve(allLocs[loc.fromID]);
  loc.type = WHATIS::AT;
  loc.x = coordsFromID.first + loc.x;
  loc.y = coordsFromID.second + loc.y;
  return {loc.x, loc.y};
}

pl solveBetween(Location &loc)
{
  pl coordsBetweenID1 = solve(allLocs[loc.between1]);
  pl coordsBetweenID2 = solve(allLocs[loc.between2]);
  loc.type = WHATIS::AT;
  loc.x = (coordsBetweenID1.first + coordsBetweenID2.first) / 2;
  loc.y = (coordsBetweenID1.second + coordsBetweenID2.second) / 2;
  return {loc.x, loc.y};
}

pl solve(Location &loc)
{
  switch (loc.type)
  {
  case WHATIS::AT:
    return {loc.x, loc.y};
  case WHATIS::FROM:
    return solveFrom(loc);
  case WHATIS::BETWEEN:
    return solveBetween(loc);
  default:
    cout << "Wtf" << endl;
    return {-1, -1};
  }
}

int main()
{
  char c;
  do
  {
    c = cin.get();
    if (c == EOF)
      break;
    cin.putback(c);
    readInput();
  } while (cin.get() != -1);
  pl coordsShovel = solve(allLocs["SHOVEL"]);
  cout << coordsShovel.first << ' ' << coordsShovel.second << endl;
  return 0;
}