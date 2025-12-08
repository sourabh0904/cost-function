#include <iostream>
#include <vector>
#include <cmath>
#include <limits>
#include <unordered_set>
#include <unordered_map>
#include "exprtk.hpp"
#include <fstream>
using namespace std;

// inline long long cost(long long currentCost, long long edgeWeight)
// {
//     return currentCost + edgeWeight;
// }

// vector<long long> dijkstra(int n, int source, vector<vector<pair<int, int>>> &adj)
// {
//     const long long INF = LLONG_MAX;
//     vector<long long> dist(n, INF);

//     priority_queue<pair<long long, int>,
//                    vector<pair<long long, int>>,
//                    greater<pair<long long, int>>>
//         pq;

//     dist[source] = 0;
//     pq.push({0, source});

//     while (!pq.empty())
//     {
//         auto [curCost, u] = pq.top();
//         pq.pop();

//         if (curCost > dist[u])
//             continue;

//         for (auto [v, weight] : adj[u])
//         {
//             long long newCost = cost(curCost, weight);

//             if (newCost < dist[v])
//             {
//                 dist[v] = newCost;
//                 pq.push({newCost, v});
//             }
//         }
//     }

//     return dist;
// }

// costFunction::costFunction(/* args */)
// {
// }

// costFunction::~costFunction()
// {
// }

int actual(int w, int x, int c)
{
    int y = w * x + c;
    return y;
};

bool isOperatorOrNumberOrFunction(const string &token)
{
    static unordered_set<string> functions = {
        "sin", "cos", "tan", "log", "sqrt", "exp", "abs", "pi", "e"};

    if (functions.count(token))
    {
        return true;
    }

    if (token == "+" || token == "-" || token == "*" || token == "/" || token == "^")
        return true;

    for (char c : token)
        if (!(isdigit(c) || c == '.'))
            return false;
    return true;
}

unordered_set<string> extractVariables(const string &eq)
{
    unordered_set<string> vars;
    string token = "";

    for (char c : eq)
    {
        if (isalpha(c))
        {
            token += c;
        }
        else
        {
            if (!token.empty() && !isOperatorOrNumberOrFunction(token))
                vars.insert(token);
            token.clear();
        }
    }

    if (!token.empty() && !isOperatorOrNumberOrFunction(token))
        vars.insert(token);

    return vars;
}

// evaluate the eqatuion.

string equationString;

double evaluate(double x_val, unordered_map<string, double> &varMap)
{
    exprtk::symbol_table<double> table;

    table.add_variable("x", x_val);

    // loop for seprate variables like (w,b ... );
    for (auto &p : varMap)
    {
        table.add_variable(p.first, p.second);
    }

    table.add_constants();

    exprtk::expression<double> expr;
    expr.register_symbol_table(table);

    exprtk::parser<double> parser;

    // compile equation string
    if (!parser.compile(equationString, expr))
    {
        cout << "Error: Invalid Equation." << endl;
        return 0;
    }

    return expr.value();
}

int main()
{

    // int w , x , c ;
    // double x;
    // string equation;
    cout << "Enter equation";

    // for custom curve input i have used getline funtion because cin will not take spaces as an input .

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, equationString);

    while (equationString.empty())
    {
        cout << "Equation cannot be empty! Enter again: ";
        getline(cin, equationString);
    }

    unordered_set<string> variables = extractVariables(equationString);

    cout << "\n Detected variables: ";
    for (auto &v : variables)
    {
        cout << v << " ";
    }
    cout << endl;

    unordered_map<string, double> varMap;

    for (auto &v : variables)
    {
        if (v == "x")
            continue;

        cout << "Enter value for " << v << ": ";
        cin >> varMap[v];
    }

    int m;

    cout << "\nEnter number of data points: ";
    cin >> m;

    vector<double> x_values(m), actual_values(m);

    for (int i = 0; i < m; i++)
    {
        cout << "Enter x value " << i + 1 << ": ";
        cin >> x_values[i];

        cout << "Enter actual y " << i + 1 << ": ";
        cin >> actual_values[i];
    }

    double cost = 0;

    ofstream file("output.csv");
    file << "x,predicted,actual\n";

    for (int i = 0; i < m; i++)
    {
        double predicted = evaluate(x_values[i], varMap);
        double actual = actual_values[i];

        file << x_values[i] << "," << predicted << "," << actual << "\n";

        double error = predicted - actual;
        cost += error * error;
    }

    file.close();
    cost /= m;

    cout << "\nFinal output = " << cost << endl;

    system("python3 plot.py");

    // cin >> x;
    // // int result = actual(w, x, c);
    // cout << equationString << endl;

    // double result = evaluate(x);
    // cout << result;

    return 0;
}
