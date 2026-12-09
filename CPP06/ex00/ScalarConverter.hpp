/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: retr0 <retr0@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/21 16:39:20 by retr0             #+#    #+#             */
/*   Updated: 2026/04/22 18:57:20 by retr0            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCALAR_HPP
#define SCALAR_HPP

#include <string>
#include <iostream>
#include <cstdlib>
#include <iomanip>
#include <cmath>

#define INT_MAX 2147483647
#define INT_MIN -2147483648
#define FLT_MAX 340282346638528859811704183484516925440.0000000000000000
#define FLT_MIN -340282346638528859811704183484516925440.0000000000000000

class ScalarConverter
{
    private:
        ScalarConverter();
        ScalarConverter(const ScalarConverter &other);
        ScalarConverter& operator=(const ScalarConverter &other);
        ~ScalarConverter();

    public:
        static void convert(std::string value);
};

#endif