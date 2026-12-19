#pragma once

#include "uincampus/etudiant.hpp"
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

struct LigneClassement {
    int rang;
    const Etudiant* etudiant;
};

class Promotion {
  public:
    static constexpr std::size_t effectifMax = 200;

    explicit Promotion(std::string nom);
    [[nodiscard]] const std::string& nom() const { return nom_; }
    [[nodiscard]] std::size_t effectif() const { return etudiants_.size(); }
    [[nodiscard]] const std::vector<Etudiant>& etudiants() const { return etudiants_; }
    void inscrire(Etudiant etudiant);
    [[nodiscard]] bool estInscrit(std::string_view matricule) const;
    [[nodiscard]] const Etudiant* chercher(std::string_view matricule) const;
    [[nodiscard]] Etudiant retirer(std::string_view matricule);
    [[nodiscard]] std::vector<LigneClassement> classement() const;

  private:
    std::string nom_;
    std::vector<Etudiant> etudiants_;
};

} // namespace uin
