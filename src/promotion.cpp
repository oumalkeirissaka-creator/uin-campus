#include "uincampus/promotion.hpp"
#include "uincampus/erreurs.hpp"
#include <algorithm>
#include <cmath>
#include <format>
#include <stdexcept>
#include <type_traits>
#include <utility>
namespace uin {
static_assert(std::is_nothrow_move_constructible_v<Note>);
static_assert(std::is_nothrow_move_constructible_v<UE>);
static_assert(std::is_nothrow_move_constructible_v<Etudiant>);
static_assert(std::is_nothrow_move_assignable_v<Etudiant>);
Promotion::Promotion(std::string nom) : nom_{std::move(nom)}
{
    if (nom_.empty()) {
        throw std::invalid_argument("Promotion : le nom est obligatoire");
    }
}

void Promotion::inscrire(Etudiant etudiant)
{
    if (etudiants_.size() >= effectifMax) {
        throw CapaciteAtteinte{
            std::format("{} : effectif maximal atteint ({} étudiants)", nom_, effectifMax)};
    }
    if (estInscrit(etudiant.matricule().texte())) {
        throw ConflitDonnees{
            std::format("Le matricule {} est déjà inscrit en {}", etudiant.matricule(), nom_)};
    }
    etudiants_.push_back(std::move(etudiant));
}
bool Promotion::estInscrit(std::string_view matricule) const
{
    return chercher(matricule) != nullptr;
}
const Etudiant* Promotion::chercher(std::string_view matricule) const
{
    for (const Etudiant& e : etudiants_) {
        if (e.matricule().texte() == matricule)
            return &e;
    }
    return nullptr;
}
Etudiant Promotion::retirer(std::string_view matricule)
{
    for (auto it = etudiants_.begin(); it != etudiants_.end(); ++it) {
        if (it->matricule().texte() == matricule) {
            Etudiant retire = std::move(*it);
            etudiants_.erase(it);
            return retire;
        }
    }
    throw std::out_of_range(std::format("Aucun etudiant de matricule {} en {}", matricule, nom_));
}
auto Promotion::classement() const -> std::vector<LigneClassement>
{
    std::vector<const Etudiant*> tries;
    tries.reserve(etudiants_.size());
    for (const Etudiant& e : etudiants_) {
        if (e.aDesResultats()) {
            tries.push_back(&e);
        }
    }
    std::ranges::stable_sort(
        tries, [](const Etudiant* a, const Etudiant* b) { return a->moyenne() > b->moyenne(); });

    std::vector<LigneClassement> resultat;
    resultat.reserve(tries.size());
    int rang = 0;
    for (std::size_t i = 0; i < tries.size(); ++i) {
        if (i == 0 || std::abs(tries[i]->moyenne() - tries[i - 1]->moyenne()) >= 0.005) {
            rang = static_cast<int>(i) + 1;
        }
        resultat.push_back(LigneClassement{rang, tries[i]});
    }
    return resultat;
}
} // namespace uin
