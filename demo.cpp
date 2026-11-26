#include "uincalculs/calculs.hpp"
#include "uincalculs/regles.hpp"

#include <array>
#include <print>

int main()
{
    constexpr std::array notes{12.0, 15.0, 14.5};
    const auto stats = uin::calculerStatistiques(notes);
    const double moyenne = uin::arrondir(stats.moyenne);
    std::println("Moyenne : {:.2f} — mention : {}", moyenne,
                 uin::libelle(uin::mentionPour(moyenne)));
}
