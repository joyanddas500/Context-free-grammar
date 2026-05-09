#include <bits/stdc++.h>
using namespace std;

const char EPSILON = '0';

// In this program, uppercase letters are treated as non-terminals.
bool isNonTerminal(char ch)
{
    return ch >= 'A' && ch <= 'Z';
}

// Adds one set into another and tells us if anything new was added.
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

// Finds FIRST for a full string like "ABC", not only for one symbol.
set<char> firstOfString(const string &symbols, const map<char, set<char>> &firstSet)
{
    set<char> result;

    // Empty part after a symbol means epsilon can be used.
    if (symbols.empty())
    {
        result.insert(EPSILON);
        return result;
    }

    bool allCanBeEpsilon = true;

    for (char symbol : symbols)
    {
        // A terminal starts the string directly, so it becomes FIRST.
        if (!isNonTerminal(symbol))
        {
            result.insert(symbol);
            allCanBeEpsilon = false;
            break;
        }

        auto found = firstSet.find(symbol);
        if (found != firstSet.end())
        {
            // Add everything from FIRST(symbol) except epsilon for now.
            for (char ch : found->second)
            {
                if (ch != EPSILON)
                    result.insert(ch);
            }

            if (found->second.count(EPSILON) == 0)
            {
                // If this symbol cannot be epsilon, later symbols do not matter.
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

    // 0 is used here as epsilon, so the grammar input stays easy to type.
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
        // Keeping non-terminals uppercase avoids confusion with terminals.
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
        // A production like a|0 is split into separate right-hand sides.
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

    // Create empty FIRST and FOLLOW sets for every non-terminal first.
    for (char nonTerminal : nonTerminals)
    {
        firstSet[nonTerminal];
        followSet[nonTerminal];
    }

    bool changed = true;
    // Keep updating FIRST sets until no set changes anymore.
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

    // The start symbol always gets end-marker in its FOLLOW set.
    followSet[startSymbol].insert('$');

    changed = true;
    // Keep updating FOLLOW sets until they become stable.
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

                    // beta is the part that appears after the current non-terminal.
                    string beta = rhs.substr(i + 1);
                    set<char> betaFirst = firstOfString(beta, firstSet);

                    // FIRST(beta), without epsilon, goes into FOLLOW(symbol).
                    if (addSet(followSet[symbol], betaFirst, false))
                        changed = true;

                    if (beta.empty() || betaFirst.count(EPSILON) > 0)
                    {
                        // If beta can vanish, FOLLOW(lhs) also belongs to FOLLOW(symbol).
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
