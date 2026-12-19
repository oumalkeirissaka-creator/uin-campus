#include "uincampus/matricule.hpp"
#include "uincampus/erreurs.hpp"
#include <charconv>
#include <stdexcept>
#include <utility>

namespace uin {

Matricule::Matricule(std::string texte) : texte_{std::move(texte)}
{
    if (!estValide(texte_)) {
        throw std::invalid_argument{"Matricule invalide : " + texte_};
    }
}

bool Matricule::estValide(std::string_view texte)
{
    // Format attendu : UIN-AAAA-NNN  -> 12 caracteres
    if (texte.size() != 12) {
        return false;
    }
    if (texte.substr(0, 4) != "UIN-") {
        return false;
    }
    if (texte[8] != '-') {
        return false;
    }

    int annee = 0;
    int numero = 0;

    auto resAnnee = std::from_chars(texte.data() + 4, texte.data() + 8, annee);
    if (resAnnee.ec != std::errc() || resAnnee.ptr != texte.data() + 8) {
        return false;
    }

    auto resNumero = std::from_chars(texte.data() + 9, texte.data() + 12, numero);
    if (resNumero.ec != std::errc() || resNumero.ptr != texte.data() + 12) {
        return false;
    }

    if (annee < 2000 || annee > 2100) {
        return false;
    }
    if (numero < 1 || numero > numeroMax) {
        return false;
    }
    return true;
}

int Matricule::annee() const
{
    return std::stoi(texte_.substr(4, 4));
}

int Matricule::numero() const
{
    return std::stoi(texte_.substr(9, 3));
}

Matricule::Generateur::Generateur(int annee, int dernierNumero)
    : annee_{annee}, dernierNumero_{dernierNumero}
{
    if (annee_ < 2000 || annee_ > 2100) {
        throw std::invalid_argument{"Annee invalide pour le generateur"};
    }
    if (dernierNumero_ < 0 || dernierNumero_ >= numeroMax) {
        throw std::invalid_argument{"Dernier numero invalide pour le generateur"};
    }
}

Matricule Matricule::Generateur::suivant()
{
    if (dernierNumero_ >= numeroMax) {
        throw CapaciteAtteinte{
            std::format("Plus aucun numéro de matricule disponible pour {}", annee_)};
    }
    Matricule m{std::format("{}-{:04}-{:03}", prefixe, annee_, dernierNumero_ + 1)};
    // peut échouer : rien n'est modifié
    ++dernierNumero_;
    // ne peut pas échouer
    return m;
}
} // namespace uin
