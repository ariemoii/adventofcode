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

enum TypeButtons
{
  APPEND_BUTTON,
  MULT_BUTTON,
  DIV_BUTTON,
  REPLACE_BUTTON,
  OCT_BUTTON,
  REMOVE_BUTTON
};

struct Command
{
  TypeButtons typeBut;

  Command(TypeButtons type) : typeBut(type) {}

  virtual ll execute(ll num) = 0;

  virtual ~Command() = default;
};

struct AppendButton : public Command
{
  AppendButton(int val) : Command(APPEND_BUTTON), appendVal(val) {};
  int appendVal;

  ll execute(ll num) override
  {
    if (!num)
    {
      return appendVal;
    }

    ll temp = appendVal;
    ll multiplier = 1;
    do
    {
      multiplier *= 10;
      temp /= 10;
    } while (temp != 0);
    ll returning = num * multiplier + appendVal;
    if (returning > 9999)
      return num;
    return returning;
  }
};

struct MulButton : public Command
{
  MulButton(int val) : Command(MULT_BUTTON), mulVal(val) {};
  int mulVal;

  ll execute(ll num) override
  {
    if (num * mulVal > 9999)
    {
      return num;
    }
    return num * mulVal;
  }
};

struct DivButton : public Command
{
  DivButton(int val) : Command(DIV_BUTTON), divVal(val) {};
  int divVal;

  ll execute(ll num) override
  {
    if (num / divVal > 9999)
      return divVal;
    return num / divVal;
  }
};

struct ReplaceButton : public Command
{
  ReplaceButton(int valToReplace, int valToReplaceTo) : Command(REPLACE_BUTTON), valToReplace(valToReplace), valToReplaceTo(valToReplaceTo) {};
  int valToReplace;
  int valToReplaceTo;

  ll execute(ll num) override
  {
    string numAsString = to_string(num);
    for (auto &c : numAsString)
    {
      if (c - '0' == valToReplace)
        c = valToReplaceTo + '0';
    }
    ll returning = stoll(numAsString);
    if (returning > 9999)
      return num;
    return returning;
  }
};

struct OctButton : public Command
{
  OctButton() : Command(OCT_BUTTON) {};

  ll execute(ll num) override
  {
    stringstream ss;
    ss << oct << num;
    ll returning = stoll(ss.str());
    if (returning > 9999)
      return num;
    return returning;
  }
};

struct RemoveButton : public Command
{
  RemoveButton() : Command(REMOVE_BUTTON) {};

  ll execute(ll num) override
  {
    return num / 10;
  }
};

vector<unique_ptr<Command>> buttons;

void readButton()
{
  getc(stdin);
  int firstChar = getchar();
  if (firstChar == '*')
  {
    int x;
    cin >> x;
    buttons.push_back(make_unique<MulButton>(x));
    getchar();
    return;
  }
  if (firstChar == '/')
  {
    int x;
    cin >> x;
    buttons.push_back(make_unique<DivButton>(x));
    getchar();
    return;
  }
  if (firstChar == 'o')
  {
    buttons.push_back(make_unique<OctButton>());
    string throwaway;
    cin >> throwaway;
    return;
  }
  if (firstChar == 'b')
  {
    buttons.push_back(make_unique<RemoveButton>());
    string throwaway;
    cin >> throwaway;
    return;
  }
  cin.putback(firstChar);
  int x;
  cin >> x;
  char nextChar = getchar();
  if (nextChar == '-')
  {
    getchar();
    int y;
    cin >> y;
    // x becomes y
    buttons.push_back(make_unique<ReplaceButton>(x, y));
    getchar();
    return;
  }
  buttons.push_back(make_unique<AppendButton>(x));
  return;
}

unordered_set<ll> numsReachable;

void populateSet(ll startNum)
{
  ll setSizeFirst = numsReachable.size();
  if (startNum <= 9999)
    numsReachable.insert(startNum);
  if (setSizeFirst == numsReachable.size())
  {
    return;
  }

  for (auto &com : buttons)
  {
    populateSet(com->execute(startNum));
  }
}

int main()
{
  char nextChar = ' ';
  int returnVal;
  do
  {
    readButton();
  } while (cin.get(nextChar));
  buttons.pop_back();
  populateSet(0);

  ll total = 0;

  for (auto num : numsReachable)
  {
    total += num;
  }

  cout << total << endl;
  return 0;
}