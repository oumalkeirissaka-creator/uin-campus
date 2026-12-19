#include "uincampus/administratif.hpp"
#include <format>
#include <utility>

namespace uin {

Administratif::Administratif(EtatCivil etatCivil, std::string_view poste, std::string_view service)
    : Personne{std::move(etatCivil)}, poste_{poste}, service_{service}
{
    verifierNonVide(poste_, "Le poste");
    verifierNonVide(service_, "Le service");
}

std::string Administratif::presentation() const
{
    return std::format("Administratif {} - {} ({})", nomComplet(), poste_, service_);
}

} // namespace uin
