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

int main()
{
  string program;
  cin >> program;
  ll total = 0;
  int start = getPos('r');
  for (char c : program)
  {
    int end = getPos(c);
    total += (((end - start + 6) % 6) > 0) ? ((end - start + 6) % 6) : 6;
    start = end;
  }

  cout << total << endl;

  return 0;
}