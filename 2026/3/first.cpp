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

int main()
{

  string line;
  while (getline(cin, line))
  {
    grid.push_back(line);
  }

  ll total = 0;

  for (int i = 0; i < grid.size(); i++)
  {
    for (int j = 0; j < grid[0].size(); j++)
    {
      // loop in row-major order
      char cell = grid[i][j];
      if (cell != '#')
        continue;
      ll iPrev = i, jPrev = j;
      ll lengthSide = 0;
      while (true)
      {
        // check diagonal
        i++;
        j++;
        lengthSide++;
        if (i >= grid.size() || j >= grid[0].size())
        {
          i = iPrev;
          j = jPrev;
          break;
        }

        if (grid[i][j] != '#')
          continue;
        if (grid[i][j - lengthSide] != '#')
          continue;
        if (grid[i - lengthSide][j] != '#')
          continue;
        total++;
      }
    }
  }

  cout << total << endl;

  return 0;
}