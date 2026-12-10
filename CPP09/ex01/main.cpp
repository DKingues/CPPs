/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dicosta- <dicosta-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 18:02:24 by dicosta-          #+#    #+#             */
/*   Updated: 2026/12/08 16:44:05 by dicosta-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

bool parseInput(int ac, char** av)
{
    if (ac != 2)
        return (std::cout << "Error: not enough arguments." << std::endl, false); 

    std::string input = av[1];
    
    if (input.empty())
        return (std::cout << "Error: not enough arguments." << std::endl, false);

    int number = 0;
    int signal = 0;

    for (size_t i = 0; i < input.size(); i++)
    {
        if (input[i] == '+' || input[i] == '-' || input[i] == '*' || input[i] == '/')
            signal++;
        else if (isdigit(input[i]))
            number++;
        if (signal >= number)
            return (std::cout << "Error: invalid input." << std::endl, false);
        if (!isdigit(input[i]) && !isspace(input[i]) && (input[i] != '+' && input[i] != '-' && input[i] != '*' && input[i] != '/'))
            return (std::cout << "Error: invalid input." << std::endl, false);
        if (i > 0 && (isdigit(input[i]) && isdigit(input[i - 1])))
            return (std::cout << "Error: invalid input => " << input[i - 1] << input[i] << std::endl, false);
    }
    if (number - signal != 1)
        return (std::cout << "Error: invalid input, number of signals." << std::endl, false);
    return (true);
}

int main(int ac, char** av)
{
    if (!parseInput(ac, av))
        return (0);
    std::string input = av[1];
    std::stack<long> rpn;
    long rhs;
    long lhs;

    for (size_t i = 0; i < input.size(); i++)
    {
        if (!isdigit(input[i]) && !isspace(input[i]))
        {
            rhs = rpn.top();
            rpn.pop();
            lhs = rpn.top();
            rpn.pop();
        }
        if (input[i] == '+')
            rpn.push(lhs + rhs);
        else if (input[i] == '-')
            rpn.push(lhs - rhs);
        else if (input[i] == '*')
            rpn.push(lhs * rhs);
        else if (input[i] == '/')
            rpn.push(lhs / rhs);
        else if(!isspace(input[i]))
            rpn.push(input[i] - 48);
    }
    
    if(!rpn.empty())
    {
        std::cout << rpn.top() << std::endl;
        rpn.pop();    
    }
}