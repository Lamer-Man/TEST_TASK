#include <bits/stdc++.h>
#include <unordered_set>


std::unordered_set<std::string> ops = {"+", "-", "*", "/", "="};
std::unordered_set<std::string> brcs = {"(", ")"};
std::unordered_set<char> numbers = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

// left - оператор из стека, right - текущий оператор
// если left < right - вернули false и сунули right в стек
bool priority(const std::string left, const std::string right)
{
    if (left == "=")
        return false;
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

void set(std::string var, double_t val)
{
    if (was.find(var) == was.end())
    {
        getid[var] = ++id;
        getvar[id] = var;
        was.insert(var);
        
    }
    getval[getid[var]] = val;
}

double_t calculate(const std::string expr)
{
    std::stack<std::string> vals;
    std::stringstream ss(expr);
    std::string token;
    bool set_includes = false;

    while(ss >> token)
    {
        if (ops.find(token) != ops.end() && token != "=")
        {
            if (vals.size() < 2)
                throw std::runtime_error("INCORRECT EXPRESSION");
            std::string left = vals.top();
            vals.pop();
            std::string right = vals.top();
            vals.pop();
            double_t ans = operation(std::stod(right), std::stod(left), token);
            vals.push(std::to_string(ans));
        }
        else if (token == "=")
        {
            set_includes = true;
            if (vals.size() < 2)
                throw std::runtime_error("INCORRECT EXPRESSION");
            std::string left = vals.top();
            vals.pop();
            std::string right = vals.top();
            vals.pop();
            set(right, std::stod(left));
            vals.push(left);
        }
        else
            vals.push(token);
    }
    if (vals.size() != 1)
        throw std::runtime_error("INCORRECT EXPRESSION");
    return std::stod(vals.top());
}
