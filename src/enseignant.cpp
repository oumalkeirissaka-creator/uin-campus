#include "uincampus/enseignant.hpp"
#include <algorithm>
#include <format>
#include <stdexcept>
#include <type_traits>
#include <utility>

static_assert(std::is_polymorphic_v<uin::Enseignant>);
static_assert(std::is_final_v<uin::Enseignant>);
static_assert(!std::is_default_constructible_v<uin::Enseignant>);
namespace uin {

std::string to_string(Grade grade)
{
    switch (grade) {
    case Grade::Assistant:
        return "Assistant";
    case Grade::MaitreAssistant:
        return "Maître-assistant";
    case Grade::MaitreDeConferences:
        return "Maître de conférences";
    case Grade::Professeur:
        return "Professeur";
    }
    return "Inconnu";
}

Enseignant::Enseignant(EtatCivil etatCivil, Grade grade, std::string_view specialite)
    : Personne{std::move(etatCivil)}, grade_{grade}, specialite_{specialite}
{
    verifierNonVide(specialite_, "La spécialité");
}

std::string Enseignant::presentation() const
{
    return std::format("Enseignant {} - {} ({})", nomComplet(), to_string(grade_), specialite_);
}

void Enseignant::affecter(std::string_view cours)
{
    verifierNonVide(cours, "Le cours");
    if (enseigne(cours))
        throw std::invalid_argument(std::format("Déjà affecté à {}", cours));
    cours_.emplace_back(cours);
}

bool Enseignant::enseigne(std::string_view cours) const
{
    return std::find(cours_.begin(), cours_.end(), cours) != cours_.end();
}
std::string Enseignant::nomComplet() const
{
    // Règle du cours : Dr à partir de Maître-assistant
    if (grade_ == Grade::MaitreAssistant || grade_ == Grade::MaitreDeConferences ||
        grade_ == Grade::Professeur) {
        return std::format("Dr {} {}", prenom(), nom());
    }
    return Personne::nomComplet();
}

} // namespace uin
