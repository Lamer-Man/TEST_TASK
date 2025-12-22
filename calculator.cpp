#include <bits/stdc++.h>
#include <unordered_set>

std::unordered_set<std::string> ops = {"+", "-", "*", "/"};
std::unordered_set<std::string> brcs = {"(", ")"};

// left - оператор из стека, right - текущий оператор
// если left < right - вернули false и сунули right в стек
bool priority(const std::string left, const std::string right)
{
    if ((left == "+" || left == "-") && (right == "*" || right == "/"))
        return false;
    if (left == "(")
        return false;
    return true;
}

std::string to_polish_notation(const std::string expr)
{
    std::string res = "";
    std::stack<std::string> opstack;
    std::string curnum = "";
    for (auto i : expr)
    {
        std::string temp = "";
        temp += i;
        if (i == '(')
            opstack.push(temp);
        else if (i == ')')
        {
            if (!(curnum.empty()))
            {
                res += curnum + " ";
                curnum = "";
            }
            while(opstack.top() != "(")
            {
                res += opstack.top();
                opstack.pop();
                res += " ";
            }
            opstack.pop();
        }
        else if (ops.find(temp) != ops.end())
        {
            while(opstack.size() && priority(opstack.top(), temp))
            {
                res += opstack.top();
                res += " ";
                opstack.pop();
            }
            opstack.push(temp);
        }
        else if (i == ' ')
        {
            if (!curnum.empty())
            {
                res += curnum;
                res += " ";
                curnum = "";                
            }
        }
        else 
        {
            curnum += i;
        }
    }
    if (!(curnum.empty()))
        res += curnum + ' ';
    while(!(opstack.empty()))
    {
        res += opstack.top();
        res += " ";
        opstack.pop();
    }
    return res;
}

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
            double_t ans = operation(right, left, token);
            vals.push(ans);
        }
        else
            vals.push(std::stod(token));
    }
    if (vals.size() != 1)
        throw std::runtime_error("INCORRECT EXPRESSION");
    return vals.top();
}