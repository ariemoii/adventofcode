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
  SIDE_OF_BETWEEN,
  NO_TYPE
};

struct Operation
{
  WHATIS type;
  int x;
  int y;
  string IDBetween1;
  string IDBetween2;
  string IDFrom;
  string IDMiddleBetween;
  string IDOppositeBetween;
  unordered_set<string> dependencies;
};

unordered_set<string> knownLocations;

struct Location
{
  int x = -1;
  int y = -1;
  string ID;
  vector<Operation> allOperations;
  WHATIS type = WHATIS::NO_TYPE;
};

unordered_map<string, Location>
    allLocs;

/**
 * AT: then it will be at allLoc[ID].x,y;
 * FROM: deps at allLoc[id][operation].deps; how much to op.x, op.y
 * BETWEEN: deps at allLoc[id][operation].deps; between IDBetween1 & IDBetween2
 * SIDE_OF_BETWEEN: deps at allLoc[id][operation].deps; middle at IDMIDDLebeween, side at IDOppositeBetween
 *
 */

void readInput()
{
  string ID;
  Operation op;
  cin >> ID;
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
    cin >> op.IDFrom;
    op.x = x;
    op.y = y;
    op.type = WHATIS::FROM;
    op.dependencies.insert(op.IDFrom);
    allLocs[ID].allOperations.push_back(op);
    string secondID;
    Operation secondOP;
    secondOP.type = WHATIS::FROM;
    secondOP.x = op.x * -1;
    secondOP.y = op.y * -1;
    secondID = op.IDFrom;
    secondOP.IDFrom = ID;
    secondOP.dependencies.insert(secondOP.IDFrom);
    allLocs[secondID].allOperations.push_back(secondOP);
    return;
  }
  if (c == 'a')
  {
    cin >> helpstring;
    int x, y;
    cin >> x;
    cin.get();
    cin >> y;
    Location &loc = allLocs[ID];
    loc.x = x;
    loc.y = y;
    loc.type = WHATIS::AT;
    knownLocations.insert(ID);
    return;
  }
  cin >> helpstring;
  cin >> op.IDBetween1 >> helpstring >> op.IDBetween2;

  op.type = WHATIS::BETWEEN;
  op.dependencies.insert(op.IDBetween1);
  op.dependencies.insert(op.IDBetween2);
  Operation op2, op3;
  op2.type = WHATIS::SIDE_OF_BETWEEN;
  op3.type = WHATIS::SIDE_OF_BETWEEN;
  op2.IDMiddleBetween = ID;
  op3.IDMiddleBetween = ID;
  op2.IDOppositeBetween = op.IDBetween1;
  op3.IDOppositeBetween = op.IDBetween2;
  op2.dependencies.insert(op2.IDMiddleBetween);
  op2.dependencies.insert(op2.IDOppositeBetween);
  op3.dependencies.insert(op3.IDMiddleBetween);
  op3.dependencies.insert(op3.IDOppositeBetween);
  allLocs[op.IDBetween2].allOperations.push_back(op2);
  allLocs[op.IDBetween1].allOperations.push_back(op3);
  allLocs[ID].allOperations.push_back(op);
}

bool allDepsKnown(unordered_set<string> &depsIDs)
{
  for (auto &dep : depsIDs)
  {
    if (!knownLocations.count(dep))
    {
      return false;
    }
  }
  return true;
}

void solve()
{
  for (auto &loc : allLocs)
  {
    if (knownLocations.count(loc.first))
    {
      // we know the location directly
      continue;
    }
    if (loc.first == "X")
    {
      cout << "founfd X" << endl;
    }
    for (auto &ops : loc.second.allOperations)
    {
      if (loc.first == "X")
      {
        cout << "its deps are" << endl;
        for (auto &dep : ops.dependencies)
        {
          cout << dep << endl;
        }
      }
      if (allDepsKnown(ops.dependencies))
      {
        knownLocations.insert(loc.first);
        if (ops.type == WHATIS::FROM)
        {
          allLocs[loc.first].x = allLocs[ops.IDFrom].x + ops.x;
          allLocs[loc.first].y = allLocs[ops.IDFrom].y + ops.y;
          break;
        }
        if (ops.type == WHATIS::BETWEEN)
        {
          allLocs[loc.first].x = (allLocs[ops.IDBetween1].x + allLocs[ops.IDBetween2].x) / 2;
          allLocs[loc.first].y = (allLocs[ops.IDBetween1].y + allLocs[ops.IDBetween2].y) / 2;
          break;
        }
        if (ops.type == WHATIS::SIDE_OF_BETWEEN)
        {
          allLocs[loc.first].x = (allLocs[ops.IDMiddleBetween].x * 2 - allLocs[ops.IDOppositeBetween].x);
          allLocs[loc.first].y = (allLocs[ops.IDMiddleBetween].y * 2 - allLocs[ops.IDOppositeBetween].y);
          break;
        }
        if (ops.type == WHATIS::NO_TYPE)
        {
          cout << "huh" << endl;
        }
      }
    }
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
  int sizeFirst = knownLocations.size();
  do
  {
    sizeFirst = knownLocations.size();
    solve();
  } while (sizeFirst < knownLocations.size());
  Location &loc = allLocs["X"];
  cout << loc.x << ' ' << loc.y << endl;
  return 0;
}

// for (auto &i : allLocs)
// {
//   cout << "for loc = " << i.first << endl;
//   for (auto &j : i.second.allOperations)
//   {
//     if (knownLocations.count(i.first))
//     {
//       cout << "we know at" << endl;
//     }
//     for (auto &k : j.dependencies)
//     {
//       cout << k << endl;
//     }
//     cout << "noew op" << endl;
//   }
// }