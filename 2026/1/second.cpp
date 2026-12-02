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

vl histogram;

int main()
{
  histogram.resize(1000);
  ll x;
  while (cin >> x)
  {
    histogram[x]++;
  }
  ll firstMax, secondMax, thirdMax;
  ll freqFirst = INF, freqSec = INF, freqThird = INF;

  for (int i = 0; i < histogram.size(); i++)
  {
    if (histogram[i] == 0)
      continue;
    if (histogram[i] < freqThird)
    {
      thirdMax = i;
      freqThird = histogram[i];
    }
    if (freqThird < freqSec)
    {
      swap(freqThird, freqSec);
      swap(secondMax, thirdMax);
    }
    if (freqSec < freqFirst)
    {
      swap(freqFirst, freqSec);
      swap(firstMax, secondMax);
    }
    if (freqThird < freqFirst)
    {
      swap(freqThird, freqFirst);
      swap(firstMax, thirdMax);
    }
  }
  cout << firstMax * secondMax * thirdMax << endl;
  return 0;
}