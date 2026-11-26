#include "uincalculs/calculs.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>

namespace uin {
Statistiques calculerStatistiques(std::span<const double> notes)
{
    assert(!notes.empty() && "calculerStatistiques() : aucune note");
    const auto [minimum, maximum] = std::ranges::minmax(notes);
    double somme{};
    for (const double note : notes) somme += note;
    const double moyenne = somme / static_cast<double>(notes.size());
    double sommeCarres{};
    for (const double note : notes) {
        const double ecart = note - moyenne;
        sommeCarres += ecart * ecart;
    }
    return {minimum, maximum, moyenne,
            std::sqrt(sommeCarres / static_cast<double>(notes.size()))};
}

double arrondir(double valeur, int decimales)
{
    const double facteur = std::pow(10.0, static_cast<double>(decimales));
    return std::round(valeur * facteur) / facteur;
}
} // namespace uin
