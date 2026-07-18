#include <iostream>
#include <string>
#include <stdexcept>
#include<cmath>

double readDouble(const std::string& message)
{
    while (true)
    {
        try
        {
            std::string input;
            std::cout << message;
            std::getline(std::cin, input);

            size_t pos;
            double value = std::stod(input, &pos);

            // Vérifie que toute la chaîne a été convertie
            if (pos != input.length() ) {
                throw std::invalid_argument("Extra characters");
            }
            else if (value < 0.0) {
                throw std::out_of_range("Extra characters");
            }

            return value;
        }
        catch (const std::invalid_argument&)
        {
            std::cout << "Entrer un nombre.\n";
        }
        catch (const std::out_of_range&)
        {
            std::cout << "Entrer un nombre positif .\n";
        }
    }
}

int readint(const std::string& message)
{
    while (true)
    {
        try
        {
            std::string input;
            std::cout << message;
            std::getline(std::cin, input);

            size_t pos;
            int value = std::stoi(input, &pos);

            // Vérifie que toute la chaîne a été convertie
            if (pos != input.length() && value != 1 && value != 2)
                throw std::invalid_argument("Extra characters");

            return value;
        }
        catch (const std::invalid_argument&)
        {
            std::cout << "Invalid input.Entrer 1 ou 2 o.\n";
        }
        catch (const std::out_of_range&)
        {
            std::cout << "Number out of range. Please try again.\n";
        }
    }
}


int readint6(const std::string& message)
{
    while (true)
    {
        try
        {
            std::string input;
            std::cout << message;
            std::getline(std::cin, input);

            size_t pos;
            int value = std::stoi(input, &pos);

            // Vérifie que toute la chaîne a été convertie
            if (value != 1 && value != 2 && value != 3 && value != 4 && value != 5 && value != 6)
                throw std::invalid_argument("Extra characters");

            return value;
        }
        catch (const std::invalid_argument&)
        {
            std::cout << "Invalid input.Entrer 1 ..... 6 o.\n";
        }
        catch (const std::out_of_range&)
        {
            std::cout << "Number out of range. Please try again.\n";
        }
    }
}


int readint4(const std::string& message)
{
    while (true)
    {
        try
        {
            std::string input;
            std::cout << message;
            std::getline(std::cin, input);

            size_t pos;
            int value = std::stoi(input, &pos);

            // Vérifie que toute la chaîne a été convertie
            if ( value != 1 && value != 2 && value != 3 && value != 0)
                throw std::invalid_argument("Extra characters");

            return value;
        }
        catch (const std::invalid_argument&)
        {
            std::cout << "Invalid input.Entrer 1, 2, 3 or 0 o.\n";
        }
        catch (const std::out_of_range&)
        {
            std::cout << "Number out of range. Please try again.\n";
        }
    }
}



double roundN(double value, int n) {
    double factor = std::pow(10.0, n);
    return std::round(value * factor) / factor;
}