#include <iostream>
#include <unordered_map>

namespace Math
{
    inline double factorial(int n)
    {
        std::unordered_map<int, double> lookup = {
            {0, 1},
            {1, 1},
            {2, 2},
            {3, 6},
            {4, 24},
            {5, 120},
            {6, 720},
            {7, 5040},
            {8, 40320},
            {9, 362880},
            {10, 3628800},
            {11, 39916800},
            {12, 479001600},
            {13, 6227020800},
            {14, 87178291200},
            {15, 1307674368000},
            {16, 20922789888000},
            {17, 355687428096000},
            {18, 6402373705728000},
            {19, 121645100408832000},
            {20, 2432902008176640000}
        };
        if (n < 0) 
        {
            return 0;
        }
        if (n >= 0 && n <= 20) 
        {
            return lookup[n];
        }
        else 
        {
            // TODO: implement an algorithm for factorials greater than 20
            return 0;
        }
    }
    inline float pow(float base, float exponent)
    {
        float result = 1.0f;
        bool negative = false;
        if (exponent < 0)
        {
            negative = true;
            exponent *= -1;
        }

        for (int i = 0; i < exponent; i++)
        {
            result *= base;
        }
        if (negative == true)
        {
            result = 1 / result;
        }
        return result;
    }
    inline float sin(float num)
    {
        float series = num - (pow(num, 3) / factorial(3)) + (pow(num, 5) / factorial(5))
         - (pow(num, 7) / factorial(7)) + (pow(num, 9) / factorial(9)) - (pow(num, 11) / factorial(11))
         + (pow(num, 13) / factorial(13)) - (pow(num, 15) / factorial(15)) + (pow(num, 17) / factorial(17))
         - (pow(num, 19) / factorial(19));
        
        return series;
    }
    inline float cos(float num)
    {
        float series = 1 - (pow(num, 2) / factorial(2)) + (pow(num, 4) / factorial(4))
         - (pow(num, 6) / factorial(6)) + (pow(num, 8) / factorial(8)) - (pow(num, 10) / factorial(10))
         + (pow(num, 12) / factorial(12)) - (pow(num, 14) / factorial(14)) + (pow(num, 16) / factorial(16))
         - (pow(num, 18) / factorial(18)) + (pow(num, 20) / factorial(20));
        
        return series;
    }
    inline float tan(float num)
    {
        return sin(num) / cos(num);
    }
}