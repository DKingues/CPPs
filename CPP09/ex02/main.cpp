/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dicosta- <dicosta-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 18:02:24 by dicosta-          #+#    #+#             */
/*   Updated: 2026/12/08 18:34:26 by dicosta-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

/*
    Must be able to use positive integer sequence as argument
    Must use merge-insert sort algorithm to sort
    Needs to use Ford-Johnson Algorithm
    Display all errors
    Must use at least 2 different containers (std::vector std::list std::deque)
    Must be able to deal with at least 3000 ints

    First line: "Show unsorted stack"
    Second Line: "Show sorted stack"

    Third : show time of one container
    Fourth: show time of other container
*/

bool parseInput(int ac, char **av)
{
    if (ac < 2)
        return (std::cout << "Error: not enough arguments." << std::endl, false); 
}

int main (int ac, char **av)
{
    if (!parseInput(ac, av))
        return (0);

    std::vector<int> numbers;
    
}