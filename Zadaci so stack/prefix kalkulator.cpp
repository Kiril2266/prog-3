#include <iostream>
#include <stack>
#include <string>

using namespace std;

bool isoperator(char c)
{
    return c == '+' || c == '-' || c == '*' || c == '/';
}

int main()
{
    string x;
    cin >> x;

    stack<int> s;

    for (int i = x.size() - 1; i >= 0; i--)
    {
        if (isoperator(x[i]))
        {
            int a = s.top();
            s.pop();

            int b = s.top();
            s.pop();

            if (x[i] == '+') s.push(a + b);
            if (x[i] == '-') s.push(a - b);
            if (x[i] == '*') s.push(a * b);
            if (x[i] == '/') s.push(a / b);
        }
        else
        {
            s.push(x[i] - '0');
        }
    }

    int rez = s.top();

    cout << rez;

    return 0;
}
