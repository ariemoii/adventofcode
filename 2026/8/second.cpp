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

string passWord;

void constructPassword(int passStart, int passLength)
{
  int currLen = 1;
  while (passWord.size() < passStart + passLength)
  {
    string iterationString = passWord.substr(currLen - 1, currLen);
    reverse(all(iterationString));
    passWord.append(iterationString);
    currLen++;
  }
}

char charAt(ll pos)
{
  while (pos >= passWord.size())
  {
    ll posRelativeToAdded = pos - passWord.size();
    ll iteration = (-1 + sqrt(8 * posRelativeToAdded + 1)) / 2;
    ll remainder = posRelativeToAdded - iteration * (iteration + 1) / 2;
    ll whichStep = iteration + 1;
    pos = 2 * whichStep - 2 - remainder;
  }
  return passWord[pos];
}

int main()
{
  string seed;
  string helpstring;
  cin >> seed >> seed;
  ll passStart;
  ll passLength;
  cin >> helpstring >> helpstring >> passStart;
  cin >> helpstring >> helpstring >> passLength;
  passWord.append(seed);

  cout << seed << " " << passStart << ' ' << passLength << endl;

  for (int i = -1; i < passLength - 1; i++)
  {
    cout << charAt(100000000000000 + passStart + i);
  }
  cout << endl;

  return 0;
}