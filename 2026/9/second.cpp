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

enum fromWhereComingIn
{
  ABOVE,
  BELOW,
  LEFT,
  RIGHT,
};

vector<vector<bool>> visited;

int requiredTiles = 0;

fromWhereComingIn startReturnFrom;

bool connectsFrom(char c, fromWhereComingIn direction)
{
  switch (direction)
  {
  case ABOVE:
    return c == '|' || c == 'L' || c == 'J';

  case BELOW:
    return c == '|' || c == 'F' || c == '7';

  case LEFT:
    return c == '-' || c == '7' || c == 'J';

  case RIGHT:
    return c == '-' || c == 'F' || c == 'L';
  }

  return false;
}

fromWhereComingIn oppositeDirection(fromWhereComingIn direction)
{
  switch (direction)
  {
  case ABOVE:
    return BELOW;
  case BELOW:
    return ABOVE;
  case LEFT:
    return RIGHT;
  case RIGHT:
    return LEFT;
  }

  return ABOVE;
}

bool isPipe(char c)
{
  return c == '|' || c == '-' || c == 'F' || c == '7' || c == 'L' || c == 'J';
}

fromWhereComingIn getOutgoingDirection(
    char c,
    fromWhereComingIn incoming)
{
  for (int d = ABOVE; d <= RIGHT; d++)
  {
    auto direction = static_cast<fromWhereComingIn>(d);

    if (direction != incoming && connectsFrom(c, direction))
    {
      return direction;
    }
  }

  return incoming;
}

bool followsRules(char c, int i, int j)
{
  if (!isPipe(c))
    return false;

  char above = whatCharAt(i - 1, j);
  char left = whatCharAt(i, j - 1);
  char right = whatCharAt(i, j + 1);
  char below = whatCharAt(i + 1, j);

  int numConnections = 0;

  if (above != '.' &&
      connectsFrom(c, ABOVE) != canConnectAbove(above))
    return false;

  if (below != '.' &&
      connectsFrom(c, BELOW) != canConnectBelow(below))
    return false;

  if (left != '.' &&
      connectsFrom(c, LEFT) != canConnectLeft(left))
    return false;

  if (right != '.' &&
      connectsFrom(c, RIGHT) != canConnectRight(right))
    return false;

  return true;
}

bool followsRules(char c, int i, int j, fromWhereComingIn fromWhere)
{
  return connectsFrom(c, fromWhere) && followsRules(c, i, j);
}

bool backTracking(int i, int j, fromWhereComingIn fromWhere, int length)
{
  if (i < 0 || i >= grid.size() ||
      j < 0 || j >= grid[0].size())
  {
    return false;
  }

  if (i == 0 && j == 0 && length > 0)
  {
    cout << "back at 0 0. length = " << length << endl;
    cout << "came from " << fromWhere << endl;
    if (fromWhere != RIGHT)
      return false;
    return length >= requiredTiles - 1;
  }

  if (visited[i][j])
  {
    cout << "found lloop" << endl;
    return false;
  }

  char originalChar = grid[i][j];

  vector<char> candidates;

  if (isPipe(originalChar))
  {
    candidates.push_back(originalChar);
  }
  else if (originalChar == '.')
  {

    if (fromWhere == ABOVE)
    {
      candidates = {'|', 'J', 'L'};
    }
    else if (fromWhere == LEFT)
    {
      candidates = {'-', 'J', '7'};
    }
    else if (fromWhere == BELOW)
    {
      candidates = {'|', '7', 'F'};
    }
    else if (fromWhere == RIGHT)
    {
      candidates = {'-', 'L', 'F'};
    }
  }
  else
  {
    return false;
  }

  visited[i][j] = true;

  for (char c : candidates)
  {
    if (!followsRules(c, i, j, fromWhere))
      continue;

    fromWhereComingIn outgoing = getOutgoingDirection(c, fromWhere);

    int ni = i;
    int nj = j;

    switch (outgoing)
    {
    case ABOVE:
      ni--;
      break;

    case BELOW:
      ni++;
      break;

    case LEFT:
      nj--;
      break;

    case RIGHT:
      nj++;
      break;
    }
    grid[i][j] = c;

    if (length == 0)
    {
      startReturnFrom = fromWhere;
    }

    if (backTracking(ni, nj, oppositeDirection(outgoing), length + 1))
    {
      return true;
    }
    grid[i][j] = originalChar;
  }

  visited[i][j] = false;

  return false;
}

int main()
{
  string line;
  while (cin >> line)
  {
    grid.push_back(line);
  }

  if (grid.empty())
    return 0;

  while (1)
  {
    int numUpdated = updateGrid();
    if (numUpdated == 0)
    {
      break;
    }
  }

  requiredTiles = 0;
  visited.resize(grid.size(), vector<bool>(grid[0].size(), false));

  for (int i = 0; i < grid.size(); i++)
  {
    for (int j = 0; j < grid[0].size(); j++)
    {
      if (grid[i][j] != '#')
      {
        requiredTiles++;
      }
    }
  }

  printGrid();

  ll total = countNumMicroSecond();
  cout << total << endl;

  bool success = backTracking(0, 0, fromWhereComingIn::RIGHT, 0);
  cout << "finsished backtracking " << endl;
  printGrid();
  cout << countNumMicroSecond() << endl;
  return 0;
}