#include "uincampus/etudiant.hpp"
#include <cassert>
#include <format>
#include <stdexcept>
#include <utility>

namespace uin {

Etudiant::Etudiant(Identite identite)
    : Personne(EtatCivil{identite.nom, identite.prenom}), identite_{std::move(identite)}
{
    if (identite_.nom.empty() || identite_.prenom.empty()) {
        throw std::invalid_argument(std::format(
            "Étudiant {} : le nom et le prénom sont obligatoires", identite_.matricule.texte()));
    }
}

Etudiant::Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats)
    : Etudiant(std::move(identite))
{
    for (const auto& [ue, note] : resultats) {
        enregistrerResultat(ue, note);
    }
}

std::string Etudiant::nomComplet() const
{
    return std::format("{} {}", identite_.prenom, identite_.nom);
}

void Etudiant::enregistrerResultat(std::shared_ptr<const UE> ue, Note note)
{
    if (!ue) {
        throw std::invalid_argument("Etudiant::enregistrerResultat : UE absente");
    }
    for (ResultatUE& resultat : resultats_) {
        if (resultat.ue->code() == ue->code()) {
            resultat.note = note;
            return;
        }
    }
    resultats_.push_back(ResultatUE{.ue = std::move(ue), .note = note});
}
double Etudiant::moyenne() const
{
    assert(aDesResultats() && "Etudiant::moyenne() : aucun résultat");
    double sommePonderee{0.0};
    double sommeCoefficients{0.0};
    for (const auto& [ue, note] : resultats_) {
        sommePonderee += note.valeur() * ue->coefficient();
        sommeCoefficients += ue->coefficient();
    }
    return sommePonderee / sommeCoefficients;
}

int Etudiant::creditsObtenus() const
{
    int total = 0;
    for (const auto& r : resultats_) {
        if (r.note.valeur() >= 10.0) {
            total += r.ue->credits();
        }
    }
    return total;
}

int Etudiant::creditsInscrits() const
{
    int total = 0;
    for (const auto& r : resultats_) {
        total += r.ue->credits();
    }
    return total;
}
Mention Etudiant::mention() const
{
    return mentionPour(moyenne());
}

} // namespace uin
