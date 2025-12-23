#include <iostream>
#include <stack>
#include <string>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <map>
#include <cctype>
#include <unordered_set>
#include "variables.cpp"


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

bool is_variable_char(char c) {
    return isalpha(c) || c == '_';
}

std::string to_polish_notation(const std::string expr)
{
    std::string res = "";
    std::stack<std::string> opstack;
    std::string curnum = "";
    std::string current_variable = ""; 

    for (auto i : expr)
    {
        std::string temp = "";
        temp += i;

        if (isdigit(i) || i == '.') {
            if (!current_variable.empty()) {
                res += current_variable + " ";
                current_variable = "";
            }
            curnum += i;
        }
        else if (is_variable_char(i)) {
            if (!curnum.empty()) {
                res += curnum + " ";
                curnum = "";
            }
            current_variable += i;
        }
        else if (i == '(')
        {
            if (!(curnum.empty())) { res += curnum + " "; curnum = ""; }
            if (!(current_variable.empty())) { res += current_variable + " "; current_variable = ""; }
            opstack.push(temp);
        }
        else if (i == ')')
        {
            if (!(curnum.empty())) { res += curnum + " "; curnum = ""; }
            if (!(current_variable.empty())) { res += current_variable + " "; current_variable = ""; }
            while(!opstack.empty() && opstack.top() != "(")
            {
                res += opstack.top();
                opstack.pop();
                res += " ";
            }
            if (!opstack.empty() && opstack.top() == "(")
                opstack.pop();
            else
                throw std::runtime_error("Mismatched parentheses!");
        }
        else if (ops.find(temp) != ops.end())
        {
            if (!(curnum.empty())) { res += curnum + " "; curnum = ""; }
            if (!(current_variable.empty())) { res += current_variable + " "; current_variable = ""; }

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
            if (!current_variable.empty())
            {
                res += current_variable;
                res += " ";
                current_variable = "";                
            }
        }
    }
    if (!(curnum.empty()))
        res += curnum + ' ';
    if (!(current_variable.empty()))
        res += current_variable + ' ';

    while(!(opstack.empty()))
    {
        if (opstack.top() == "(" || opstack.top() == ")")
             throw std::runtime_error("Mismatched parentheses at end!");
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
            std::string right_str = vals.top();
            vals.pop();
            std::string left_str = vals.top();
            vals.pop();

            double_t right_val = 0.0;
            double_t left_val = 0.0;
            
            try {
                right_val = std::stod(right_str);
            } catch(...) {
                if (was.find(right_str) != was.end()) {
                    right_val = getval[getid[right_str]];
                } else {
                    throw std::runtime_error("Unknown variable: " + right_str);
                }
            }

            try {
                left_val = std::stod(left_str);
            } catch(...) {
                 if (was.find(left_str) != was.end()) {
                    left_val = getval[getid[left_str]];
                } else {
                    throw std::runtime_error("Unknown variable: " + left_str);
                }
            }


            double_t ans = operation(left_val, right_val, token);
            vals.push(std::to_string(ans));

        }
        else if (token == "=")
        {
            set_includes = true;
            if (vals.size() < 2)
                throw std::runtime_error("INCORRECT ASSIGNMENT EXPRESSION");
            std::string right_val_str = vals.top();
            vals.pop();
            std::string left_var_name = vals.top();
            vals.pop();
            
            double_t right_val = 0.0;
             try {
                right_val = std::stod(right_val_str);
            } catch(...) {
                 if (was.find(right_val_str) != was.end()) {
                    right_val = getval[getid[right_val_str]];
                } else {
                    throw std::runtime_error("Unknown variable used in assignment: " + right_val_str);
                }
            }

            set(left_var_name, right_val);
            vals.push(std::to_string(right_val));
        }
        else
            vals.push(token);
    }
    if (vals.size() != 1)
        throw std::runtime_error("INCORRECT EXPRESSION FORMAT");
    
    std::string final_result_str = vals.top();
     try {
        return std::stod(final_result_str);
    } catch(...) {
         if (was.find(final_result_str) != was.end()) {
            return getval[getid[final_result_str]];
        } else {
            throw std::runtime_error("Unknown final result variable: " + final_result_str);
        }
    }
}
