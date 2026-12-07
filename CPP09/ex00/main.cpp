/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dicosta- <dicosta-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 19:13:15 by retr0             #+#    #+#             */
/*   Updated: 2026/12/07 18:03:01 by dicosta-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"


/*
RULES

NAME: btc XXXXXXX
MUST TAKE FILE AS ARG: (MY FILE) XXXXXXXX
LINES MUST USE "DATE | VALUE FORMAT" XXXXXXX
DATES HAVE FORMAT YEAR-MONTH-DAY XXXX
POSITIVE VALUES BETWEEN 0-1000. can be float or int XXXX

ASK how year parsing is supposed to work, if it rounds up to closest year or just doesnt take the number
*/

int parsing (int ac, char **av)
{
	std::string string;

	if (ac != 2)
		return (std::cout << "Invalid: arguments." << std::endl, 0);
	string = av[1];
	if (string.empty())
		return (std::cout << "Invalid: string is empty." << std::endl, 0);
	return (1);
}

int parseOutput(std::string date, double ammount)
{

    size_t firstDash = date.find('-');
    size_t secondDash = date.find('-', firstDash + 1);
    long year = std::strtol(date.substr(0, firstDash).c_str(), NULL, 10);
    long month = std::strtol(date.substr(firstDash + 1, secondDash - (firstDash + 1)).c_str(), NULL, 10);
    long day = std::strtol(date.substr(secondDash + 1, date.find(' ', secondDash + 1) - (secondDash + 1)).c_str(), NULL, 10);


    const int days[13] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (month > 12 || month == 0)
        return (std::cout << "Error: invalid input => " << year << "-" << month << "-" << day << std::endl, 0);
    else if (day > days[month - 1])
    {
            if (day == 29 && (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0)))
            {
            }
            else
                return (std::cout << "Error: invalid date => " << year << "-" << month << "-" << day << std::endl, 0);
    }
    if (ammount < 0)
        return (std::cout << "Error: negative ammount." << std::endl, 0);
    else if(ammount > 1000)
        return (std::cout << "Error: ammount too high." << std::endl, 0);
    return (1);
}

int main(int ac, char **av)
{
    if (parsing(ac, av))
    {
        std::ifstream file("data.csv");
        std::ifstream inputFile(av[1]);

        if (file.is_open() && inputFile.is_open())
        {
            std::string line;
            std::map <std::string, double> rates;

            while(getline(file, line))
            {
                size_t commaPos = line.find(',');
                if (commaPos == std::string::npos)
                    continue;
                std::string date = line.substr(0, commaPos);
                std::string rateStr = line.substr(commaPos + 1);

                double rate = std::strtod(rateStr.c_str(), NULL);

                rates[date] = rate;
            }
            line.clear();
            while (getline(inputFile, line))
            {
                if (isdigit(line[0]))
                {
                    
                    size_t sepPos = line.find('|');
                    if (sepPos == std::string::npos)
                    {
                        std::cout << "Error: invalid input => " <<  line << std::endl;
                        continue;
                    }
                    
                    std::string date = line.substr(0, sepPos);
                    std::string ammountStr = line.substr(sepPos + 1);

                    double ammount = std::strtod(ammountStr.c_str(), NULL);
                    
                    std::map<std::string, double>::const_iterator it = rates.lower_bound(date);

                    if (it == rates.end() || it->first != date)
                    {
                        if (it == rates.begin())
                        {
                            std::cout << "Error: date not found";
                        }
                        it--;
                    }
                    double rate = it->second;

                    if (parseOutput(date, ammount))
                        std::cout << date << "=> " << rate << " = " << rate * ammount << std::endl; 
                }
            }
        }
    }
}
