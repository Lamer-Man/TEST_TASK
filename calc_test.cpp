#include "calculator.cpp"

int main()
{
    std::cout << "CORRECT" << std::endl;
    std::string expr;
    std::getline(std::cin, expr);
    std::string opn = to_polish_notation(expr);
    std::cout << calculate(opn) << std::endl;
    return 0;
}