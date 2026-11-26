#include <cassert>
#include <cstddef>
#include <print>
#include <vector>

struct TableauDynamique {
    double* donnees{nullptr};
    std::size_t taille{0};
    std::size_t capacite{0};
};

void ajouter(TableauDynamique& tableau, double valeur)
{
    if (tableau.taille == tableau.capacite) {
        const std::size_t nouvelleCapacite = tableau.capacite == 0 ? 4 : tableau.capacite * 2;
        double* nouveau = new double[nouvelleCapacite];
        for (std::size_t i{}; i < tableau.taille; ++i) {
            nouveau[i] = tableau.donnees[i];
        }
        delete[] tableau.donnees;
        tableau.donnees = nouveau;
        tableau.capacite = nouvelleCapacite;
    }
    tableau.donnees[tableau.taille] = valeur;
    ++tableau.taille;
}

double& element(TableauDynamique& tableau, std::size_t indice)
{
    assert(indice < tableau.taille && "element() : indice hors limites");
    return tableau.donnees[indice];
}

void liberer(TableauDynamique& tableau)
{
    delete[] tableau.donnees;
    tableau.donnees = nullptr;
    tableau.taille = 0;
    tableau.capacite = 0;
}

int main()
{
    TableauDynamique manuel;
    for (int i{}; i < 10; ++i) {
        ajouter(manuel, 10.0 + static_cast<double>(i));
        std::println("tableau manuel : taille {:>2}, capacité {:>2}", manuel.taille,
                     manuel.capacite);
    }
    element(manuel, 0) = 12.5;
    std::println("première note : {}", element(manuel, 0));
    liberer(manuel);

    std::vector<double> moderne;
    for (int i{}; i < 10; ++i) {
        moderne.push_back(10.0 + static_cast<double>(i));
        std::println("std::vector : taille {:>2}, capacité {:>2}", moderne.size(),
                     moderne.capacity());
    }
    const std::vector<double> copie = moderne;
    std::println("copie sûre : {} notes, première valeur {}", copie.size(), copie.front());
}
