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

struct indicator
{
  vector<bool> isLightOn;
  vector<vector<int>> buttons;
  vector<int> joltage;

  friend ostream &operator<<(ostream &out, const indicator &ind)
  {
    out << "Lights: \n";
    for (bool light : ind.isLightOn)
    {
      out << light << " ";
    }

    out << "\nButtons: \n";
    for (vector<int> button : ind.buttons)
    {
      for (int part : button)
      {
        out << part << ' ';
      }
      out << '\n';
    }

    out << "\njoltage: \n";
    for (int jol : ind.joltage)
    {
      out << jol << ' ';
    }

    return out;
  }
};

vector<indicator> indicators;

// also extracts start and ending square brackets
void readLightState(stringstream &ss, indicator &ind)
{
  char c = ' ';
  while (c != ']')
  {
    ss >> c;
    if (c == '#')
    {
      ind.isLightOn.push_back(true);
    }
    if (c == '.')
    {
      ind.isLightOn.push_back(false);
    }
  }
}

void readButton(stringstream &ss, vector<int> &button)
{
  char c;
  ss >> c;

  while (ss.peek() != ')')
  {
    int num;
    ss >> num;
    button.push_back(num);

    ss >> c;
  }

  ss >> c;
}

void readButtons(stringstream &ss, indicator &ind)
{
  char c;

  while (ss >> c && c == '(')
  {
    ss.putback(c);

    ind.buttons.push_back({});
    readButton(ss, ind.buttons.back());
  }

  if (c == '{')
    ss.putback(c);
}

void readInput()
{
  string line;
  cout << "started" << endl;
  getline(cin, line);
  cout << "ended" << endl;

  stringstream ss(line);

  indicator ind;

  readLightState(ss, ind);
  cout << "read lights" << endl;

  readButtons(ss, ind);
  cout << "readButtons" << endl;

  indicators.push_back(ind);
}

int main()
{
  readInput();

  cout << indicators[0];

  return 0;
}