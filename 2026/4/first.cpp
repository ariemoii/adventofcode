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

bool checkPattern(string barcode, vector<char> &pattern)
{
  if (pattern.size() > barcode.size())
    return false;
  for (int barIdx = 0; barIdx < barcode.length(); barIdx++)
  {
    if (barcode[barIdx] == '?')
    {
      barcode[barIdx] = pattern[barIdx % pattern.size()];
    }

    if (barcode[barIdx] != pattern[barIdx % pattern.size()])
    {
      return false;
    }
  }

  return true;
}

int createPatternAndCheck(string &barcode, vector<char> &pattern, int lengthPattern, int idx)
{
  if (lengthPattern == 0)
  {
    // we finished creating the pattern
    if (checkPattern(barcode, pattern))
    {
      return pattern.size();
    }
    else
    {
      return INF;
    }
  }

  pattern[idx] = 'r';
  int result = createPatternAndCheck(barcode, pattern, lengthPattern - 1, idx + 1);
  pattern[idx] = 'g';
  result = min(createPatternAndCheck(barcode, pattern, lengthPattern - 1, idx + 1), result);
  pattern[idx] = 'y';
  result = min(createPatternAndCheck(barcode, pattern, lengthPattern - 1, idx + 1), result);
  pattern[idx] = 'o';
  result = min(createPatternAndCheck(barcode, pattern, lengthPattern - 1, idx + 1), result);
  pattern[idx] = 'v';
  result = min(createPatternAndCheck(barcode, pattern, lengthPattern - 1, idx + 1), result);
  pattern[idx] = 'b';
  result = min(createPatternAndCheck(barcode, pattern, lengthPattern - 1, idx + 1), result);
  return result;
}

int checkAllPatterns(string &barcode)
{
  for (int patternLen = 1; patternLen <= barcode.size(); patternLen++)
  {
    vector<char> pattern(patternLen);
    if (createPatternAndCheck(barcode, pattern, patternLen, 0) != INF)
    {
      return patternLen;
    }
  }
  return INF;
}

int main()
{
  string barcode;
  int total = 0;
  while (cin >> barcode)
  {
    total += checkAllPatterns(barcode);
  }

  cout << total << endl;

  return 0;
}