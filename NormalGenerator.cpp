#include<iostream>
#include "NormalGenerator.h"
#include <random>
#include<vector>
#include <cmath>

/*
 * Constructeur de la classe NormalGenerator
 * Initialise la distribution et le générateur aléatoire
 */
NormalGenerator::NormalGenerator(double mean,
    double stddev,
    unsigned int seed)
    : distribution(mean, stddev) // initialisation de la loi normale
{
    // Si aucune graine n'est fournie,
    // on utilise une source d'entropie matérielle
    if (seed == 0) {
        std::random_device rd;
        generator.seed(rd());
    }
    // Sinon, on utilise la graine fournie pour la reproductibilité
    else {
        generator.seed(seed);
    }
}


/*
 * Méthode sample
 * --------------
 * Génère un nombre aléatoire suivant la loi normale définie
 */
std::vector<double> NormalGenerator::sample(int n) {
    // La distribution transforme les nombres produits
    // par le générateur en une loi normale
    std::vector<double> alea;
    for (int i(0); i < n;i++) {
        alea.push_back(distribution(generator));
    }
    return alea;
}

double NormalGenerator::sample() {
    return distribution(generator);
}

// Fonction de répartion d'une loi normale de moyenne mean et d'écart-type stddev
double NormalGenerator::cdf(double x) const {
    // Récupération des paramètres
    double mu = distribution.mean();
    double sigma = distribution.stddev();

    // Calcul de la CDF via la fonction erf
    return 0.5 * (1.0 + std::erf((x - mu) / (sigma * std::sqrt(2.0))));
}


/*
 * Accesseur : retourne la moyenne de la loi normale
 */
double NormalGenerator::mean() const {
    return distribution.mean();
}

/*
 * Accesseur : retourne l'écart-type de la loi normale
 */
double NormalGenerator::stddev() const {
    return distribution.stddev();
}


// Surcharge de <<
std::ostream& operator<<(std::ostream& os, const std::vector<double>& vec) {
    os << "[ ";

    // Copie les éléments du vecteur vers le flux de sortie
    std::copy(vec.begin(),
        vec.end(),
        std::ostream_iterator<double>(os, " "));

    os << "]";
    return os;
}