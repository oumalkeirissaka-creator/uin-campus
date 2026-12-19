#include <algorithm>
#pragma once

#include "uincampus/matricule.hpp"
#include "uincampus/note.hpp"
#include "uincampus/personne.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"
#include <initializer_list>
#include <memory>
#include <string>
#include <vector>

namespace uin {

struct Identite {
    Matricule matricule;
    std::string nom;
    std::string prenom;
};

struct ResultatUE {
    std::shared_ptr<const UE> ue;
    Note note;
};

class Etudiant : public Personne {
  public:
    explicit Etudiant(Identite identite);
    Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats);
    [[nodiscard]] std::string_view statut() const override { return "Etudiant"; }
    [[nodiscard]] double moyenne() const;
    [[nodiscard]] int creditsObtenus() const;
    [[nodiscard]] int creditsInscrits() const;
    [[nodiscard]] Mention mention() const;
    [[nodiscard]] const ResultatUE& meilleurResultat() const;
    [[nodiscard]] const Matricule& matricule() const { return identite_.matricule; }
    [[nodiscard]] const std::string& nom() const { return identite_.nom; }
    [[nodiscard]] const std::string& prenom() const { return identite_.prenom; }
    [[nodiscard]] std::string nomComplet() const override;

    void enregistrerResultat(std::shared_ptr<const UE> ue, Note note);

    [[nodiscard]] const std::vector<ResultatUE>& resultats() const { return resultats_; }
    [[nodiscard]] bool aDesResultats() const { return !resultats_.empty(); }

  private:
    Identite identite_;
    std::vector<ResultatUE> resultats_;
};

} // namespace uin
