#ifndef    CONTROLE_DES_VARIABLES_H
#define    CONTROLE_DES_VARIABLES_H
#include<iostream>

double readDouble(const std::string& message); // Controle que l'entree est un reel

int readint(const std::string& message); // entier

int readint6(const std::string& message); // 1 à 6

int readint4(const std::string& message); // 0 à 3

double roundN(double value, int n);  // Permet d'arrondir un nombre reel
#endif
