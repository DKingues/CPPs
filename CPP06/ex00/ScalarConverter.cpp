/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dicosta- <dicosta-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 16:40:58 by retr0             #+#    #+#             */
/*   Updated: 2026/12/10 17:58:56 by dicosta-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

ScalarConverter::ScalarConverter()
{
    std::cout << "[ScalarConverter default constructor]" << std::endl;
};

ScalarConverter::ScalarConverter(const ScalarConverter &other)
{
    std::cout << "[ScalarConverter copy constructor]" << std::endl;
    *this = other;
};

ScalarConverter& ScalarConverter::operator=(const ScalarConverter &other)
{
    std::cout << "[ScalarConverter assignment operator]" << std::endl;
    if (this != &other)
    {   
    }
    return (*this);
};

ScalarConverter::~ScalarConverter()
{
    std::cout << "[ScalarConverter destructor]" << std::endl;
};

static double  parseValue(std::string &value, bool &isValid)
{
    if (value.length() == 1 && !isdigit(value[0]))
    {
        return(static_cast<double>(value[0]));
    }

    
    char *endPtr = NULL;
    double res = std::strtod(value.c_str(), &endPtr);
    size_t i = static_cast<size_t>(endPtr - value.c_str());

    if (i == 0 || (value[i] != '\0' && !(value[i] == 'f' && value[i + 1] == '\0')) || value.empty())
    {
        isValid = false;
        return (0);
    }
    else
        return (res);
};

static void    printChar(double type, bool &isValid)
{
    std::cout << "char: ";
    if (type > 31 && type < 127 && isValid)
    {
        char c = type;
        std::cout <<  "'" << c << "'";
    }
    else if ((type < 32 || type > 126) && (type >= 0 && type < 256) && isValid)
        std::cout << "Non displayable";
    else
        std::cout << "impossible";
    std::cout << std::endl;
};

static void    printInt(double type, bool &isValid)
{
    std::cout << "int: "; 
    if (type >= INT_MIN && type <= INT_MAX && isValid)
    {
        int intNumber = type;
        std::cout << intNumber;
    }
    else
        std::cout << "impossible";
    std::cout << std::endl;
};

static void    printFloat(double type, bool &isValid)
{
    std::cout << "float: ";

    if (!isValid)
        std::cout << "impossible";
    else if (type != type)
        std::cout << "nanf";
    else if ((std::isinf(type) && type < 0) || type < FLT_MIN)
        std::cout << "-inff";
    else if ((std::isinf(type) && type > 0) || type > FLT_MAX)
        std::cout << "inff";
    else
        std::cout << std::fixed << std::setprecision(1) << static_cast<float>(type) << "f";
    std::cout << std::endl;
};

static void    printDouble(double type, bool &isValid)
{
    std::cout << "double: ";

    if (!isValid)
        std::cout << "impossible";
    else if (type != type)
        std::cout << "nan";
    else if (std::isinf(type) && type < 0)
        std::cout << "-inf";
    else if (std::isinf(type) && type > 0)
        std::cout << "inf";
    else
        std::cout << std::fixed << std::setprecision(1) << type;
    std::cout << std::endl;
};

void ScalarConverter::convert(std::string value)
{
    bool isValid = true;
    double type = parseValue(value, isValid);

    std::cout << "Converted values:" << std::endl << std::endl;
    printChar(type, isValid);
    printInt(type, isValid);
    printFloat(type, isValid);
    printDouble(type, isValid);
};