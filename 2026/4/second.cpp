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

bool checkPatternLen(int patternLen, string barcode)
{
  bool isFirst = true;
  for (int i = 0; i < patternLen; i++)
  {
    for (int j = i; j < barcode.size(); j += patternLen)
    {
      // cout << "checking " << barcode[i] << " against " << barcode[j] << endl;
      if (barcode[i] == '?' && isFirst && barcode[j] != '?')
      {
        barcode[i] = barcode[j];
      }
      if (!(barcode[j] == '?' || (barcode[j] == barcode[i])))
      {
        return false;
      }
    }
  }
  return true;
}

int checkBarcode(string &barcode)
{
  for (int patternLen = 1; patternLen <= barcode.size(); patternLen++)
  {
    // cout << "patterlen is now " << patternLen << endl;
    if (checkPatternLen(patternLen, barcode))
    {
      return patternLen;
    }
  }

  return -1;
}

int main()
{
  string barcode;
  string line;
  int total = 0;
  while (cin >> line)
  {
    barcode += line;
  }
  cout << checkBarcode(barcode) << endl;

  return 0;
}