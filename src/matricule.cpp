#include "uincampus/matricule.hpp"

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
        throw std::overflow_error{"Plus de matricule disponible pour l'annee"};
    }
    ++dernierNumero_;
    std::string numero = std::to_string(dernierNumero_);
    numero = std::string(3 - numero.size(), '0') + numero;
    return Matricule{"UIN-" + std::to_string(annee_) + "-" + numero};
}

} // namespace uin
