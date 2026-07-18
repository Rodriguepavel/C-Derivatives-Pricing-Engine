#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <string>
#include "NormalGenerator.h"
#include "MonteCarlo.h"
#include "Payoff.h"
#include "Option.h"
#include "AsianOption.h"
#include "AmericanOption.h"
#include "AsianGeometricOption.h"
#include "EuropeanOption.h"
#include "DigitalOption.h"
#include "Payoff_DigitalPut.h"
#include "BinomialTreeEngine.h"
#include "PayoffCall.h"
#include "PayoffPowerPut.h"
#include "PayoffPut.h"
#include "PayoffDoubleDigital.h"
#include "Payoff_DigitalCall.h"
#include "PayoffPowerCall.h"
#include "MonteCarloEngine.h"
#include "ControleVar.h"
#include <limits>


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                   Structures pour exporter sur un CSV
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

struct HedgeStep {
    double t;
    double St;
    double delta;
    double cash;
    std::string action;
};

struct ParamsToExport {
    double S, K, r, sigma, T;
    std::string optionType;
    std::string callPut;
    std::string pricingMethod;
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                 Fonction d’écriture CSV paramètres
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void writeParamsCSV(const std::string& filename, const ParamsToExport& params) {
    std::ofstream file(filename);
    file << "Paramètre,Valeur\n";
    file << "Sous-jacent (S)," << params.S << "\n";
    file << "Strike (K)," << params.K << "\n";
    file << "Taux sans risque (r)," << params.r << "\n";
    file << "Volatilité (sigma)," << params.sigma << "\n";
    file << "Maturité (T)," << params.T << "\n";
    file << "Type option," << params.optionType << "\n";
    file << "Call ou Put," << params.callPut << "\n";
    file << "Méthode pricing," << params.pricingMethod << "\n";
    file.close();
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                             Fonction d’écriture CSV stratégie de réplication
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



void writeCSV(const std::string& filename, const std::vector<HedgeStep>& steps) {
    std::ofstream file(filename);
    file << "Temps,Sous-jacent,Delta,Cash,Action\n";
    for (const auto& step : steps) {
        file << std::fixed << std::setprecision(4)
            << step.t << ","
            << step.St << ","
            << step.delta << ","
            << step.cash << ","
            << step.action << "\n";
    }
    file.close();
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                              Struct paramètres communs
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


struct CommonParams {
    double S, K, r, T, sigma;
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                        Lecture paramètres
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


CommonParams getCommonParams() {
    CommonParams params;
    params.S = readDouble("Prix du sous-jacent (S) : ");
    params.K = readDouble("Prix d'exercice (K) : ");
    params.r = readDouble("Taux sans risque (r) : ");
    params.T = readDouble("Maturité en années (T) : ");
    params.sigma = readDouble("Volatilité (sigma) : ");
    return params;
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////////
//               Prix et réplication option européenne (Black-Scholes ou Monte Carlo)
/////////////////////////////////////////////////////////////////////////////////////////////////////////////


void priceEuropean(const CommonParams& params) {
    int type = readint("Entre 1 si Call et 2 si Put: ");
    EuropeanOption option(params.S, params.K, params.r, params.sigma, params.T, type, 0.0, 0.0);

    std::cout << "\nMéthodes de pricing disponibles :\n"
        << "1. Black-Scholes\n"
        << "2. Monte Carlo\n"
        << "Votre choix : ";

    int choice = readint("");

    ParamsToExport p;
    p.S = params.S; p.K = params.K; p.r = params.r; p.sigma = params.sigma; p.T = params.T;
    p.optionType = "Europeenne";
    p.callPut = (type == 1) ? "Call" : "Put";
    p.pricingMethod = (choice == 1) ? "Black-Scholes" : "Monte Carlo";

    writeParamsCSV("parametres_europeenne.csv", p);

    if (choice == 1) {
        int N = 10;
        double dt = params.T / N;
        NormalGenerator gen(0.0, 1.0);

        double St = params.S;
        double t = 0.0;

        double oldDelta = option.delta(St, t);

        std::vector<HedgeStep> steps;

        std::string action;
        if (oldDelta > 0)
            action = "Acheter " + std::to_string(oldDelta) + " actions";
         else if (oldDelta < 0)
              action = "Vendre " + std::to_string(-oldDelta) + " actions";
         else
         action = "Rien sur le sous-jacent";
 
        writeCSV("strategie_replication_europeenne.csv", steps);
        system("start parametres_europeenne.csv");
        system("start resultats_europeenne.csv");
        double price = option.price();
        std::cout << "Prix Black-Scholes : " << price << std::endl;
        std::cout << "Paramètres et stratégie exportés dans 'parametres_europeenne.csv' et 'strategie_replication_europeenne.csv'.\n";
    }
    else {
        int numSim = readint("Nombre de simulations : ");
        MonteCarloPricer euro(params.T, params.S, params.K, params.sigma, params.r, numSim);
        double price;
        if (type == 1) {
            PayoffCall call(params.K);
            price = euro.price(call);
            std::cout << "Prix Monte Carlo : " << price << std::endl;
        }
        else {
            PayoffPut put(params.K);
            price = euro.price(put);
            std::cout << "Prix Monte Carlo : " << price << std::endl;
        }

        std::cout << "Paramètres exportés dans 'parametres_europeenne_monteCarlo.csv'.\n";
        std::ofstream file("resultats_europeenne_monteCarlo.csv", std::ios::out | std::ios::trunc);
        file << "Prix\n" << price << "\n";
        file.close();
        system("start parametres_europeenne_monteCarlo.csv");
        system("start resultats_europeenne_monteCarlo.csv");
    }
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                        Pricing option américaine avec export paramètres et prix
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



void priceAmerican(const CommonParams& params) {
    int type = readint("Entre 1 si Call et 2 si Put: ");

    Payoff* payoffStrategy = nullptr;
    if (type == 1) payoffStrategy = new PayoffCall();
    else payoffStrategy = new PayoffPut();

    Option* myOption = new AmericanOption(params.T, params.K, payoffStrategy);

    const int numSteps = 1000;
    BinomialTreeEngine Bino(numSteps);
    double price = Bino.price(myOption, params.S, params.r, params.sigma);

    std::cout << "Prix CRR : " << price << std::endl;

    ParamsToExport p;
    p.S = params.S; p.K = params.K; p.r = params.r; p.sigma = params.sigma; p.T = params.T;
    p.optionType = "Americaine";
    p.callPut = (type == 1) ? "Call" : "Put";
    p.pricingMethod = "CRR Binomial";

    writeParamsCSV("parametres_americaine.csv", p);

    // Optionnel : exporter prix dans un fichier à part
    std::ofstream file("resultats_americaine.csv");
    file << "Prix\n" << price << "\n";
    file.close();
    system("start parametres_americaine.csv");
    system("start resultats_americaine.csv");


    std::cout << "Paramètres et résultats exportés dans 'parametres_americaine.csv' et 'resultats_americaine.csv'.\n";

    delete payoffStrategy;
    delete myOption;
}

//////////////////////////////////////////////////////////////////////////////////////////////////
//                        Pricer pour les options exotiques
//////////////////////////////////////////////////////////////////////////////////////////////////

void priceExotic(const CommonParams& params) {
    const int numSteps = 10000; // Nombre de simulations pour Monte Carlo
    MonteCarloPricer MCpricer(params.T, params.S, params.K, params.sigma, params.r, numSteps);

    Payoff* payoffStrategy = nullptr;
    Option* myOption = nullptr;
    int type;

    std::cout << "\nTypes d'options exotiques disponibles :\n"
        << "1. Asiatique (Call ou Put)\n"
        << "2. Asiatique géométrique\n"
        << "3. Double digital\n"
        << "4. Power Call\n"
        << "5. Power Put\n"
        << "6. Digital (Call ou Put)\n";

    int choice = readint("Votre choix : ");

    ParamsToExport p;
    p.S = params.S; p.K = params.K; p.r = params.r; p.sigma = params.sigma; p.T = params.T;
    p.pricingMethod = "Monte Carlo";

    switch (choice) {
    case 1: // Asiatique arithmetic
        type = readint("Entre 1 si Call et 2 si Put: ");
        if (type == 1) {
            payoffStrategy = new PayoffCall(params.K);
        }
        else {
            payoffStrategy =  new PayoffPut(params.K);
        }
        
        myOption = new AsianOption(params.T, params.K, payoffStrategy);
        std::cout << "Nombre de dates pour relevé du prix sous-jacent : ";
        int steps; std::cin >> steps;
        {
            MonteCarloEngine MCengine(numSteps, steps);
            double price = MCengine.price(myOption, params.S, params.r, params.sigma);
            std::cout << "Prix Monte Carlo : " << price << std::endl;

            p.optionType = "Asiatique";
            p.callPut = (type == 1) ? "Call" : "Put";

            writeParamsCSV("parametres_exotique.csv", p);
            std::ofstream file("resultats_exotique.csv");
            file << "Prix\n" << price << "\n";
            file.close();
            system("start parametres_exotique.csv");
            system("start resultats_exotique.csv");
        }
        break;

    case 2: // Asiatique géométrique
        type = readint("Entre 1 si Call et 2 si Put: ");
        {
            AsianGeometricOption option(params.S, params.K, params.r, params.sigma, params.T, type);
            double price = option.price();
            std::cout << "Prix analytique : " << price << std::endl;

            p.optionType = "AsiatiqueGeometrique";
            p.callPut = (type == 1) ? "Call" : "Put";

            writeParamsCSV("parametres_exotique.csv", p);
            std::ofstream file("resultats_exotique.csv");
            file << "Prix\n" << price << "\n";
            file.close();
            system("start parametres_exotique.csv");
            system("start resultats_exotique.csv");
        }
        break;

    case 3: // Double digital
    {
        double upperK;
        std::cout << "Niveau de strike supérieur : ";
        std::cin >> upperK;
        payoffStrategy = new PayoffDoubleDigital(upperK);
        double price = MCpricer.price(*payoffStrategy);
        std::cout << "Prix Monte Carlo : " << price << std::endl;

        p.optionType = "DoubleDigital";
        p.callPut = "-";

        writeParamsCSV("parametres_exotique.csv", p);
        std::ofstream file("resultats_exotique.csv");
        file << "Prix\n" << price << "\n";
        file.close();
        system("start parametres_exotique.csv");
        system("start resultats_exotique.csv");
    }
    break;

    case 4: // Power Call
    {
        int power;
        std::cout << "Entrer la puissance : ";
        std::cin >> power;
        payoffStrategy = new PayoffPowerCall(power);
        double price = MCpricer.price(*payoffStrategy);
        std::cout << "Prix Monte Carlo : " << price << std::endl;

        p.optionType = "PowerCall";
        p.callPut = "-";

        writeParamsCSV("parametres_exotique.csv", p);
        std::ofstream file("resultats_exotique.csv");
        file << "Prix\n" << price << "\n";
        file.close();
        system("start parametres_exotique.csv");
        system("start resultats_exotique.csv");
    }
    break;

    case 5: // Power Put
    {
        int power;
        std::cout << "Entrer la puissance : ";
        std::cin >> power;
        payoffStrategy = new PayoffPowerPut(power);
        double price = MCpricer.price(*payoffStrategy);
        std::cout << "Prix Monte Carlo : " << price << std::endl;

        p.optionType = "PowerPut";
        p.callPut = "-";

        writeParamsCSV("parametres_exotique.csv", p);
        std::ofstream file("resultats_exotique.csv");
        file << "Prix\n" << price << "\n";
        file.close();
        system("start parametres_exotique.csv");
        system("start resultats_exotique.csv");
    }
    break;

    case 6: // Digital Call ou Put
        type = readint("Entre 1 si Call et 2 si Put: ");
        if (type == 1) {
            payoffStrategy = new Payoff_DigitalCall(params.K);
        }
        else {
            payoffStrategy = new Payoff_DigitalPut(params.K);
        }
        double price = MCpricer.price(*payoffStrategy);
        std::cout << "Prix Monte Carlo : " << price << std::endl;

        p.optionType = "Digital";
        p.callPut = (type == 1) ? "Call" : "Put";

        writeParamsCSV("parametres_exotique.csv", p);
        {
            std::ofstream file("resultats_exotique.csv");
            file << "Prix\n" << price << "\n";
            file.close();
            system("start parametres_exotique.csv");
            system("start resultats_exotique.csv");
        }
        break;
    }

    if (payoffStrategy) delete payoffStrategy;
    if (myOption) delete myOption;

    std::cout << "Paramètres et résultats exportés dans 'parametres_exotique.csv' et 'resultats_exotique.csv'.\n";
}












////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                 Affichage du menu principal
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void printHeader() {
    std::cout << "========================================\n";
    std::cout << "   Advanced C++ Derivative Pricer       \n";
    std::cout << "========================================\n";
}

int main() {
    printHeader();
    std::cout << "Bienvenue dans le pricer d'options\n\n";

    while (true) {
        std::cout << "\nTypes d'options disponibles :\n"
            << "1. Européenne (Call et Put)\n"
            << "2. Américaine (Call et Put)\n"
            << "3. Exotique\n"
            << "0. Quitter\n";

        int choice = readint("Votre choix : ");

        if (choice == 0) break;

        CommonParams params = getCommonParams();

        switch (choice) {
        case 1:
            priceEuropean(params);
            break;
        case 2:
            priceAmerican(params);
            break;
        case 3:
            priceExotic(params);
            break;
        default:
            std::cout << "Choix invalide.\n";
        }
    }

    std::cout << "Au revoir !\n";
    return 0;
}
