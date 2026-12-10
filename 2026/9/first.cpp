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

char whatCharAt(int y, int x)
{
  if (y < 0 || y >= grid.size())
  {
    return '#';
  }
  if (x < 0 || x >= grid[0].size())
  {
    return '#';
  }
  return grid[y][x];
}

bool knownTotal(char above, char left, char right, char below)
{
  int numConnections = 0;
  if (above != '.')
  {
    numConnections++;
  }
  if (left != '.')
  {
    numConnections++;
  }
  if (right != '.')
  {
    numConnections++;
  }
  if (below != '.')
  {
    numConnections++;
  }
  return numConnections >= 2;
}

bool canConnectAbove(char above)
{
  return above == '|' || above == 'F' || above == '7';
}

bool canConnectBelow(char below)
{
  return below == '|' || below == 'L' || below == 'J';
}

bool canConnectRight(char right)
{
  return right == '-' || right == '7' || right == 'J';
}

bool canConnectLeft(char left)
{
  return left == '-' || left == 'F' || left == 'L';
}

void printGrid()
{
  for (int i = 0; i < grid.size(); i++)
  {
    for (int j = 0; j < grid[0].size(); j++)
    {
      cout << grid[i][j];
    }
    cout << endl;
  }
}

int updateGrid()
{
  int numUpdated = 0;
  for (int i = 0; i < grid.size(); i++)
  {
    for (int j = 0; j < grid[0].size(); j++)
    {
      if (whatCharAt(i, j) != '.')
      {
        continue;
      }
      char above = whatCharAt(i - 1, j);
      char left = whatCharAt(i, j - 1);
      char right = whatCharAt(i, j + 1);
      char below = whatCharAt(i + 1, j);

      if (!knownTotal(above, left, right, below))
        continue;

      // connections

      if (canConnectAbove(above))
      {
        if (canConnectBelow(below))
        {
          grid[i][j] = '|';
          numUpdated++;
        }
        if (canConnectLeft(left))
        {
          grid[i][j] = 'J';
          numUpdated++;
        }
        if (canConnectRight(right))
        {
          grid[i][j] = 'L';
          numUpdated++;
        }
      }
      if (canConnectLeft(left))
      {
        if (canConnectBelow(below))
        {
          grid[i][j] = '7';
          numUpdated++;
        }
        if (canConnectRight(right))
        {
          grid[i][j] = '-';
          numUpdated++;
        }
      }
      if (canConnectRight(right))
      {
        if (canConnectBelow(below))
        {
          grid[i][j] = 'F';
          numUpdated++;
        }
      }

      // obstructions
      if (above != '.' && !canConnectAbove(above))
      {
        if (below != '.' && !canConnectBelow(below))
        {
          grid[i][j] = '-';
          numUpdated++;
        }
        if (left != '.' && !canConnectLeft(left))
        {
          grid[i][j] = 'F';
          numUpdated++;
        }
        if (right != '.' && !canConnectRight(right))
        {
          grid[i][j] = '7';
          numUpdated++;
        }
      }
      if (left != '.' && !canConnectLeft(left))
      {
        if (below != '.' && !canConnectBelow(below))
        {
          grid[i][j] = 'L';
          numUpdated++;
        }
        if (right != '.' && !canConnectRight(right))
        {
          grid[i][j] = '|';
          numUpdated++;
        }
      }
      if (right != '.' && !canConnectRight(right))
      {
        if (below != '.' && !canConnectBelow(below))
        {
          grid[i][j] = 'J';
          numUpdated++;
        }
      }
    }
  }
  return numUpdated;
}

int getBaseTime(char c)
{
  switch (c)
  {
  case '|':
    return 2;
  case '-':
    return 3;
  case 'F':
    return 5;
  case '7':
    return 7;
  case 'L':
    return 11;
  case 'J':
    return 13;
  case '.':
    return 0;
  case '#':
    return 0;
  default:
    cout << "wtf" << endl;
    return -1;
  }
}

ll countNumMicroSecond()
{
  ll total = 0;
  for (int i = 0; i < grid.size(); i++)
  {
    for (int j = 0; j < grid[0].size(); j++)
    {
      total += (getBaseTime(grid[i][j]) * (1 + (i * 1) + (j * 1000)));
    }
  }
  return total;
}

int main()
{
  string line;
  while (cin >> line)
  {
    grid.push_back(line);
  }

  while (1)
  {
    int numUpdated = updateGrid();
    if (numUpdated == 0)
    {
      break;
    }
  }

  printGrid();
  ll total = countNumMicroSecond();
  cout << total << endl;

  return 0;
}