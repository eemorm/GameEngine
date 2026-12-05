#include <iostream>
#include <cmath>
#include <iomanip>
#include "math.hpp"

int main() 
{
    std::cout << "True Cos: " << std::fixed << std::setprecision(15) << std::tan(3.14159265358979 / 4) << std::endl;
    std::cout << "Est. Cos: " << std::fixed << std::setprecision(15) << Math::tan(3.14159265358979 / 4) << std::endl;
    return 0;
}
