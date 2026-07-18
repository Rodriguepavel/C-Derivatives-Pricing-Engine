#ifndef NORMAL_GENERATOR_H
#define NORMAL_GENERATOR_H
#include <random>


/*
 * Classe NormalGenerator
 * ----------------------
 * Cette classe encapsule un générateur de nombres aléatoires
 * suivant une loi normale (gaussienne) N(mu, sigma^2).
 *
 * Elle repose sur :
 *  - std::mt19937 : générateur pseudo-aléatoire de haute qualité
 *  - std::normal_distribution : transformation vers une loi normale
 */
class NormalGenerator {
public:
    /*
     * Constructeur
     * ------------
     * @param mean    moyenne de la loi normale
     * @param stddev  écart-type de la loi normale
     * @param seed    graine pour la reproductibilité
     *                (si seed = 0, une graine aléatoire est utilisée)
     */

    NormalGenerator(double mean = 0.0,
        double stddev = 1.0,
        unsigned int seed = 0);


    /*
     * Génère une réalisation de la variable aléatoire
     * @return un double distribué selon N(mean, stddev^2)
     */
    std::vector<double> sample(int n);

    double sample();

    // Fonction de répartition F(x) = P(X <= x)
    double cdf(double x) const;

    // Accesseurs pour les paramètres de la loi
    double mean() const;
    double stddev() const;

private:
    // Générateur pseudo-aléatoire Mersenne Twister
    std::mt19937 generator;

    // Nombre de valeurs indépendantes générées
    int n;

    // Distribution normale associée
    std::normal_distribution<double> distribution;
};


std::ostream& operator<<(std::ostream& o, const std::vector<double>& c);
#endif // NORMAL_GENERATOR_H