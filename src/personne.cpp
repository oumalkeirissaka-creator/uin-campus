#include "uincampus/personne.hpp"
#include <format>
#include <stdexcept>
#include <type_traits>
#include <utility>

static_assert(std::is_polymorphic_v<uin::Personne>);
static_assert(std::is_abstract_v<uin::Personne>);
static_assert(std::has_virtual_destructor_v<uin::Personne>);
static_assert(!std::is_default_constructible_v<uin::Personne>);
static_assert(!std::is_copy_assignable_v<uin::Personne>);
static_assert(!std::is_move_assignable_v<uin::Personne>);
namespace uin {

Personne::Personne(EtatCivil etatCivil) : etatCivil_{std::move(etatCivil)}
{
    verifierNonVide(etatCivil_.nom, "Le nom");
    verifierNonVide(etatCivil_.prenom, "Le prénom");
}

std::string Personne::nomComplet() const
{
    return std::format("{} {}", prenom(), nom());
}

void Personne::verifierNonVide(std::string_view valeur, std::string_view description)
{
    if (valeur.find_first_not_of(" \t") == std::string_view::npos) {
        throw std::invalid_argument(std::format("{} est obligatoire", description));
    }
}

} // namespace uin
