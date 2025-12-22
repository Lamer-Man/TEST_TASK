#include <bits/stdc++.h>
#include <unordered_set>

double_t operation (double_t a, double_t b, const std::string op)
{
    if (op == "+")
        return a + b;
    if (op == "-")
        return a - b;
    if (op == "*")
        return a * b;
    if (op == "/")
        return a / b;
    throw std::runtime_error("UNKNOWN OPERATION");
}

double_t calculate(const std::string expr)
{
    std::stack<double> vals;
    std::stringstream ss(expr);
    std::string token;

    std::unordered_set<std::string> ops = {"+", "-", "*", "/"};

    while(ss >> token)
    {
        if (ops.find(token) != ops.end())
        {
            if (vals.size() < 2)
                throw std::runtime_error("INCORRECT EXPRESSION");
            double_t left = vals.top();
            vals.pop();
            double_t right = vals.top();
            vals.pop();
            double_t ans = operation(left, right, token);
            vals.push(ans);
        }
        else
            vals.push(std::stod(token));
    }
    if (vals.size() != 1)
        throw std::runtime_error("INCORRECT EXPRESSION");
    return vals.top();
}