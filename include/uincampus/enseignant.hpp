#pragma once
#include "uincampus/personne.hpp"
#include <string>
#include <string_view>
#include <vector>

namespace uin {

enum class Grade { Assistant, MaitreAssistant, MaitreDeConferences, Professeur };

[[nodiscard]] std::string to_string(Grade grade);

class Enseignant final : public Personne {
  public:
    Enseignant(EtatCivil etatCivil, Grade grade, std::string_view specialite);

    [[nodiscard]] Grade grade() const { return grade_; }
    [[nodiscard]] const std::string& specialite() const { return specialite_; }
    [[nodiscard]] std::string presentation() const;
    [[nodiscard]] std::string nomComplet() const override;
    [[nodiscard]] std::string_view statut() const override { return "Enseignant"; }
    void affecter(std::string_view cours);
    [[nodiscard]] bool enseigne(std::string_view cours) const;
    [[nodiscard]] std::vector<std::string> coursEnseignes() const { return cours_; }

  private:
    Grade grade_;
    std::string specialite_;
    std::vector<std::string> cours_;
};

} // namespace uin
