#include <bits/stdc++.h>
using namespace std;

const char EPSILON = '0';

bool isNonTerminal(char ch)
{
    return ch >= 'A' && ch <= 'Z';
}

bool addSet(set<char> &target, const set<char> &source, bool includeEpsilon)
{
    bool changed = false;

    for (char ch : source)
    {
        if (ch == EPSILON && !includeEpsilon)
            continue;

        if (target.insert(ch).second)
            changed = true;
    }

    return changed;
}

set<char> firstOfString(const string &symbols, const map<char, set<char>> &firstSet)
{
    set<char> result;

    if (symbols.empty())
    {
        result.insert(EPSILON);
        return result;
    }

    bool allCanBeEpsilon = true;

    for (char symbol : symbols)
    {
        if (!isNonTerminal(symbol))
        {
            result.insert(symbol);
            allCanBeEpsilon = false;
            break;
        }

        auto found = firstSet.find(symbol);
        if (found != firstSet.end())
        {
            for (char ch : found->second)
            {
                if (ch != EPSILON)
                    result.insert(ch);
            }

            if (found->second.count(EPSILON) == 0)
            {
                allCanBeEpsilon = false;
                break;
            }
        }
        else
        {
            allCanBeEpsilon = false;
            break;
        }
    }

    if (allCanBeEpsilon)
        result.insert(EPSILON);

    return result;
}

int main()
{
    char startSymbol;
    string nonTerminalsInput;
    vector<char> nonTerminals;
    map<char, vector<string>> productions;
    map<char, set<char>> firstSet, followSet;

    cout << "Enter grammar in this format:\n";
    cout << "S ABCDE\n";
    cout << "S ABCDE\n";
    cout << "A a|0\n";
    cout << "B b|0\n";
    cout << "C c\n";
    cout << "D d|0\n";
    cout << "E e|0\n\n";

    cout << "Enter first line (start_symbol nonterminals): ";
    if (!(cin >> startSymbol >> nonTerminalsInput))
    {
        cout << "Invalid first line input.\n";
        return 1;
    }

    nonTerminals.push_back(startSymbol);
    for (char ch : nonTerminalsInput)
    {
        if (!isNonTerminal(ch))
        {
            cout << "Non-terminals should be uppercase letters.\n";
            return 1;
        }

        if (find(nonTerminals.begin(), nonTerminals.end(), ch) == nonTerminals.end())
            nonTerminals.push_back(ch);
    }

    for (char nonTerminal : nonTerminals)
    {
        char lhs;
        string rhsAll;

        cout << "Enter production for " << nonTerminal << " (example: " << nonTerminal << " a|0): ";
        if (!(cin >> lhs >> rhsAll))
        {
            cout << "Invalid production line.\n";
            return 1;
        }

        if (lhs != nonTerminal)
        {
            cout << "Expected production for " << nonTerminal << ".\n";
            return 1;
        }

        stringstream ss(rhsAll);
        string rhs;
        while (getline(ss, rhs, '|'))
        {
            if (rhs.empty())
            {
                cout << "Empty production is invalid. Use 0 for epsilon.\n";
                return 1;
            }

            productions[lhs].push_back(rhs);
        }
    }

    for (char nonTerminal : nonTerminals)
    {
        firstSet[nonTerminal];
        followSet[nonTerminal];
    }

    bool changed = true;
    while (changed)
    {
        changed = false;

        for (char lhs : nonTerminals)
        {
            for (const string &rhs : productions[lhs])
            {
                set<char> rhsFirst = firstOfString(rhs, firstSet);
                if (addSet(firstSet[lhs], rhsFirst, true))
                    changed = true;
            }
        }
    }

    followSet[startSymbol].insert('$');

    changed = true;
    while (changed)
    {
        changed = false;

        for (char lhs : nonTerminals)
        {
            for (const string &rhs : productions[lhs])
            {
                for (int i = 0; i < (int)rhs.size(); i++)
                {
                    char symbol = rhs[i];
                    if (!isNonTerminal(symbol))
                        continue;

                    string beta = rhs.substr(i + 1);
                    set<char> betaFirst = firstOfString(beta, firstSet);

                    if (addSet(followSet[symbol], betaFirst, false))
                        changed = true;

                    if (beta.empty() || betaFirst.count(EPSILON) > 0)
                    {
                        if (addSet(followSet[symbol], followSet[lhs], true))
                            changed = true;
                    }
                }
            }
        }
    }

    cout << "\nTHE GRAMMAR IS AS FOLLOWS\n\n";
    for (char lhs : nonTerminals)
    {
        for (const string &rhs : productions[lhs])
            cout << lhs << " = " << rhs << "\n";
    }

    cout << "\nFIRST\n";
    for (char nonTerminal : nonTerminals)
    {
        cout << nonTerminal << " = { ";
        for (char ch : firstSet[nonTerminal])
            cout << ch << " ";
        cout << "}\n";
    }

    cout << "\nFOLLOW\n";
    for (char nonTerminal : nonTerminals)
    {
        cout << nonTerminal << " = { ";
        for (char ch : followSet[nonTerminal])
            cout << ch << " ";
        cout << "}\n";
    }

    return 0;
}
