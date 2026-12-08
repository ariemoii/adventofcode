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

int main()
{
  string seed;
  string helpstring;
  cin >> seed >> seed;
  int passStart;
  int passLength;
  cin >> helpstring >> helpstring >> passStart;
  cin >> helpstring >> helpstring >> passLength;

  cout << seed << " " << passStart << ' ' << passLength << endl;

  passWord.append(seed);
  constructPassword(passStart, passLength);
  cout << passWord.substr(passStart - 1, passLength) << endl;
  ;
  return 0;
}