#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

enum class TypeOperation {
    Recharge,
    Paiement
};

struct Operation {
    TypeOperation type;
    std::int64_t montant;
    std::string libelle;
    std::int64_t soldeApres;
};

class CarteCampus {
public:
    CarteCampus(std::string numero, std::string matricule)
        : numero_{std::move(numero)},
          matricule_{std::move(matricule)}
    {
        if (numero_.empty() || matricule_.empty()) {
            throw std::invalid_argument(
                "Le numero et le matricule sont obligatoires");
        }
    }

    const std::string& numero() const { return numero_; }
    const std::string& matricule() const { return matricule_; }
    std::int64_t solde() const { return solde_; }
    bool estBloquee() const { return bloquee_; }

    const std::vector<Operation>& historique() const {
        return historique_;
    }

    void recharger(std::int64_t montant)
    {
        verifierOperationPossible(montant);

        if (montant > std::numeric_limits<std::int64_t>::max() - solde_) {
            throw std::overflow_error("Le solde depasserait la limite autorisee");
        }

        const std::int64_t nouveauSolde = solde_ + montant;

        historique_.push_back({
            TypeOperation::Recharge,
            montant,
            "Recharge",
            nouveauSolde
        });

        solde_ = nouveauSolde;
    }

    bool payer(std::int64_t montant, std::string_view libelle)
    {
        verifierOperationPossible(montant);

        if (montant > solde_) {
            return false;
        }

        const std::int64_t nouveauSolde = solde_ - montant;

        historique_.push_back({
            TypeOperation::Paiement,
            montant,
            std::string{libelle},
            nouveauSolde
        });

        solde_ = nouveauSolde;
        return true;
    }

    void bloquer() { bloquee_ = true; }
    void debloquer() { bloquee_ = false; }

private:
    void verifierOperationPossible(std::int64_t montant) const
    {
        if (montant <= 0) {
            throw std::invalid_argument(
                "Le montant doit etre strictement positif");
        }

        if (bloquee_) {
            throw std::logic_error("La carte est bloquee");
        }
    }

    std::string numero_;
    std::string matricule_;
    std::int64_t solde_{0};
    bool bloquee_{false};
    std::vector<Operation> historique_;
};

int main()
{
    try {
        CarteCampus carte{"C-000123", "UIN-2026-001"};

        carte.recharger(5000);

        if (!carte.payer(1500, "Cafeteria")) {
            std::cout << "Paiement refuse\n";
        }

        if (!carte.payer(4000, "Reprographie")) {
            std::cout << "Paiement refuse : solde insuffisant ("
                      << carte.solde() << " F)\n";
        }

        std::cout << "\nHistorique de la carte "
                  << carte.numero() << " :\n";

        for (const Operation& operation : carte.historique()) {
            const char* type =
                operation.type == TypeOperation::Recharge
                    ? "Recharge"
                    : "Paiement";

            std::cout << type << " | "
                      << operation.libelle << " | "
                      << operation.montant << " F | solde apres : "
                      << operation.soldeApres << " F\n";
        }

        carte.bloquer();
        carte.recharger(1000); // Cette operation declenche une exception.
    }
    catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }

    return 0;
}
