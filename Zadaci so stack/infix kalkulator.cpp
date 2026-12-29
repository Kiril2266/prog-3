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
    char p = 'p';
    int a = 0;

    for (int i = 0; i < x.size(); i++)
    {
        if (isoperator(x[i]))
        {
            if (p == 'p')
                s.push(a);

            p = x[i];
            a = 0;
        }
        else
        {
            a = a * 10 + (x[i] - '0');

            if (p != 'p' && i + 1 < x.size() && isoperator(x[i + 1]))
            {
                if (p == '*' || p == '/')
                {
                    int b = s.top();
                    s.pop();

                    if (p == '*') b *= a;
                    else b /= a;

                    s.push(b);
                }
                else
                {
                    if (p == '+') s.push(a);
                    else if (p == '-') s.push(-a);
                }

                a = 0;
            }
        }
    }

    if (p != 'p')
    {
        if (p == '*' || p == '/')
        {
            int b = s.top();
            s.pop();

            if (p == '*') b *= a;
            else b /= a;

            s.push(b);
        }
        else
        {
            if (p == '+') s.push(a);
            else if (p == '-') s.push(-a);
        }
    }
    else
    {
        s.push(a);
    }

    int rez = 0;

    while (!s.empty())
    {
        rez += s.top();
        s.pop();
    }

    cout << rez;

    return 0;
}
