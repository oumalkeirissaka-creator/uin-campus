#pragma once
#include "uincampus/personne.hpp"
#include <string>
#include <string_view>

namespace uin {

class Administratif final : public Personne {
  public:
    Administratif(EtatCivil etatCivil, std::string_view poste, std::string_view service);

    [[nodiscard]] const std::string& poste() const { return poste_; }
    [[nodiscard]] const std::string& service() const { return service_; }
    [[nodiscard]] std::string presentation() const;
    [[nodiscard]] std::string_view statut() const override { return "Personnel administratif"; }

  private:
    std::string poste_;
    std::string service_;
};

} // namespace uin
