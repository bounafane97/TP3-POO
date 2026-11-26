// Démonstration volontaire du piège de copie superficielle du TP 5.
// Compiler avec AddressSanitizer puis exécuter pour observer le double-free.
#include <cstddef>

struct TableauDynamique {
    double* donnees{nullptr};
    std::size_t taille{0};
    std::size_t capacite{0};
};

void ajouter(TableauDynamique& tableau, double valeur)
{
    if (tableau.taille == tableau.capacite) {
        const std::size_t capacite = tableau.capacite == 0 ? 4 : tableau.capacite * 2;
        double* nouveau = new double[capacite];
        for (std::size_t i{}; i < tableau.taille; ++i) nouveau[i] = tableau.donnees[i];
        delete[] tableau.donnees;
        tableau.donnees = nouveau;
        tableau.capacite = capacite;
    }
    tableau.donnees[tableau.taille++] = valeur;
}

void liberer(TableauDynamique& tableau)
{
    delete[] tableau.donnees;
    tableau.donnees = nullptr;
}

int main()
{
    TableauDynamique notes;
    ajouter(notes, 12.0);
    TableauDynamique copie = notes; // copie superficielle : même adresse dans les deux objets
    liberer(notes);
    liberer(copie); // comportement indéfini : deuxième delete[] de la même adresse
}
