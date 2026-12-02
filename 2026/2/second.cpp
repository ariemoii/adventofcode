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

int getPos(char color)
{
  switch (color)
  {
  case 'r':
    return 6;
  case 'o':
    return 1;
  case 'y':
    return 2;
  case 'g':
    return 3;
  case 'b':
    return 4;
  case 'v':
    return 5;
  default:
    cout << "wtf" << endl;
    return -1;
  }
}

int help(char color)
{
  switch (color)
  {
  case 'r':
    return 1;
  case 'o':
    return 2;
  case 'y':
    return 3;
  case 'g':
    return 4;
  case 'b':
    return 5;
  case 'v':
    return 6;
  default:
    cout << "wtf" << endl;
    return -1;
  }
}
// (((end - start + 6) % 6) > 0) ? ((end - start + 6) % 6) : 6;
int main()
{
  string program;
  cin >> program;
  sort(program.begin(), program.end(), [&](char a, char b)
       { return getPos(a) > getPos(b); });
  int start = help('r');
  ll total = 0;
  for (int i = 0; i < program.size(); i++)
  {
    int end = help(program[i]);
    total += (((end - start + 6) % 6) > 0) ? ((end - start + 6) % 6) : 6;
    start = end;
  }

  cout << total << endl;
  return 0;
}