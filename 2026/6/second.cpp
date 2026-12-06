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

struct Light
{
  int lightID = 0;
  vi connectedTo;
};

struct Coord
{
  int x;
  int y;

  bool operator==(const Coord &other) const
  {
    return x == other.x && y == other.y;
  }
};

template <typename T>
using cqueue = deque<T>;
template <typename T>
using uset = unordered_set<T>;

vector<Light> lights;

vector<Light> allLights;

unordered_set<int> seenLightIDs;

int getTotalConnected(int lightID)
{
  int totalConnected = 0;
  for (auto con : allLights[lightID].connectedTo)
  {
    if (!seenLightIDs.count(con))
      totalConnected++;
  }
  return totalConnected;
}

// return the distance to node 2026
int bfs(ll start, ll targetNode)
{
  uset<ll> visited;
  cqueue<pl> qu;
  qu.push_back({start, 1});
  visited.insert(start);

  while (!qu.empty())
  {
    auto [x, dist] = qu.front();
    qu.pop_front();

    for (auto &y : allLights[x].connectedTo)
    {
      if (y == targetNode)
      {
        return dist;
      }
      if (!visited.count(y))
      {
        qu.push_back({y, dist + 1});
        visited.insert(y);
      }
    }
  }
}

void populateVecAllReachable(vector<Coord> &vecOfAllReachable, int dist, Coord startCoord)
{

  for (int dx = -dist; dx <= dist; dx++)
  {
    int dy = dist - abs(dx);

    vecOfAllReachable.push_back({startCoord.x + dx, startCoord.y + dy});

    if (dy != 0)
    {
      vecOfAllReachable.push_back({startCoord.x + dx, startCoord.y - dy});
    }
  }
}

int main()
{
  string line;
  int maxNum = 0;
  while (getline(cin, line))
  {
    stringstream ss(line);
    Light l;
    int x;
    ss >> x;
    l.lightID = x;
    ss.get();
    maxNum = max(x, maxNum);
    while (ss >> x)
    {
      maxNum = max(x, maxNum);
      l.connectedTo.push_back(x);
      ss.get();
    }
    lights.push_back(l);
  }

  allLights.resize(maxNum + 1);
  for (int i = 1; i < allLights.size(); i++)
  {
    allLights[i].lightID = i;
  }

  for (auto &l : lights)
  {
    allLights[l.lightID] = l;
  }

  for (auto &l : lights)
  {
    for (auto con : l.connectedTo)
    {
      allLights[con].connectedTo.push_back(l.lightID);
    }
  }

  while (true)
  {
    int remaining = allLights.size() - 1 - seenLightIDs.size();

    if (remaining <= 9)
    {
      break;
    }

    vector<int> toRemove;

    for (int i = 1; i < allLights.size(); i++)
    {
      if (seenLightIDs.count(i))
        continue;

      int totalConnected = getTotalConnected(i);

      if (totalConnected < 4)
      {
        toRemove.push_back(i);
      }
    }

    for (int i : toRemove)
    {
      seenLightIDs.insert(i);
    }
  }

  Light answerLight;

  for (int i = 1; i < allLights.size(); i++)
  {
    auto &l = allLights[i];

    int totalConnected = getTotalConnected(l.lightID);
    if (totalConnected == 4 && !seenLightIDs.count(l.lightID))
    {
      answerLight = l;
      break;
    }
  }

  int distFrom1 = bfs(1, 2026);
  int distFrom2 = bfs(2, 2026);
  int distFrom3 = bfs(3, 2026);

  vector<Coord> vecAllReachable1;
  vector<Coord> vecAllReachable2;
  vector<Coord> vecAllReachable3;

  populateVecAllReachable(vecAllReachable1, distFrom1, {47, 30});
  populateVecAllReachable(vecAllReachable2, distFrom2, {29, 59});
  populateVecAllReachable(vecAllReachable3, distFrom3, {56, 35});

  cout << "dist = " << distFrom1 << ' ' << distFrom2 << ' ' << distFrom3 << endl;

  for (auto c : vecAllReachable1)
  {
    int found = 1;
    for (auto d : vecAllReachable2)
    {
      if (d == c)
      {
        found++;
      }
    }

    for (auto d : vecAllReachable3)
    {
      if (d == c)
      {
        found++;
      }
    }

    if (found == 3)
    {
      cout << c.x << ' ' << c.y << endl;
    }
  }

  return 0;
}
