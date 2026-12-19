#include "uincampus/uincampus.hpp"
#include <cstdlib>
#include <format>
#include <iostream>
#include <print>
#include <utility>
#include <vector>

[[nodiscard]] uin::Matricule saisirMatricule(uin::Matricule::Generateur& generateur)
{
    while (true) {
        const std::string saisie =
            uin::lireTexte("  Matricule (Entrée = attribution automatique) : ");
        if (saisie.empty()) {
            uin::Matricule attribue = generateur.suivant();
            std::println("  -> matricule attribué : {}", attribue);
            return attribue;
        }
        if (uin::Matricule::estValide(saisie)) {
            return uin::Matricule{saisie};
        }
        std::println("  Format attendu : {}-AAAA-NNN (ex. {}-2026-001)", uin::Matricule::prefixe,
                     uin::Matricule::prefixe);
    }
}
uin::UE saisirUE(int numero)
{
    std::println("\nUE {}", numero);
    return uin::UE{uin::lireTexteNonVide(" Code : "), uin::lireTexteNonVide(" Intitule : "),
                   uin::lireEntier(" Credits (1 a 30) : ", 1, 30),
                   uin::lireEntier(" Coefficient (1 a 10) : ", 1, 10)};
}

uin::EtatCivil saisirEtatCivil()
{
    return uin::EtatCivil{.nom = uin::lireTexteNonVide(" Nom : "),
                          .prenom = uin::lireTexteNonVide(" Prenom : ")};
}

uin::Grade saisirGrade()
{
    std::println("Grade : 1=Assistant, 2=Maitre-assistant, 3=Maitre de "
                 "conferences, 4=Professeur");
    const int choix = uin::lireEntier(" Choix (1-4) : ", 1, 4);
    return static_cast<uin::Grade>(choix - 1);
}
struct UEPlanifiee {
    uin::UE ue;
    std::unique_ptr<uin::ModeEvaluation> evaluation;
};

std::unique_ptr<uin::ModeEvaluation> saisirModeEvaluation()
{
    std::println("Mode d'evaluation : 1=Examen seul, 2=Controle continu + "
                 "examen, 3=Moyenne des devoirs");
    const int choix = uin::lireEntier(" Choix (1-3) : ", 1, 3);
    if (choix == 1)
        return std::make_unique<uin::ExamenSeul>();
    if (choix == 2) {
        const int poidsPourcent =
            uin::lireEntier(" Poids du controle continu en % (1-99, ex. 40) : ", 1, 99);
        const double poids = static_cast<double>(poidsPourcent) / 100.0;
        return std::make_unique<uin::ControleContinuEtExamen>(poids);
    }
    const int nb = uin::lireEntier(" Nombre de devoirs (>=2) : ", 2, 10);
    return std::make_unique<uin::MoyenneDesDevoirs>(nb);
}

uin::Note saisirNoteFinale(const UEPlanifiee& planifiee)
{
    std::println("  {} - {}", planifiee.ue.code(), planifiee.evaluation->description());
    std::vector<uin::Note> epreuves;
    for (std::size_t k = 0; k < planifiee.evaluation->nombreEpreuves(); ++k) {
        epreuves.push_back(uin::Note{
            uin::lireNote(std::format("  {} : ", planifiee.evaluation->libelleEpreuve(k)))});
    }
    return planifiee.evaluation->noteFinale(epreuves);
}

void afficherAnnuaire(std::span<const uin::Personne* const> personnes)
{
    std::println("\nAnnuaire ({} personnes)", personnes.size());
    for (const uin::Personne* p : personnes) {
        std::println("{:<23} {}", p->statut(), p->nomComplet());
    }
}

void afficherSignataire(std::string_view role, const uin::Personne& personne)
{
    std::println("{} : {} ({})", role, personne.nomComplet(), personne.statut());
}
void afficherReleve(const uin::Etudiant& e, const uin::Enseignant& responsable,
                    const uin::Administratif& agent)
{
    std::println("\n{:=<64}", "");
    std::println("Releve - {} ({})", e.nomComplet(), e.matricule());
    std::println("{:=<64}", "");
    for (const auto& r : e.resultats()) {
        std::println("{:<32} {:>6.2f}", r.ue.intitule(), r.note.valeur());
    }
    std::println("Moyenne : {:.2f} - {}", uin::arrondir(e.moyenne()), uin::libelle(e.mention()));
    afficherSignataire("Visa du responsable", responsable);
    afficherSignataire("Etabli par", agent);
}

void afficherClassement(const uin::Promotion& promotion, const uin::Enseignant& responsable)
{
    std::println("\n{:=<64}", "");
    std::println("Classement - {} ({} etudiant(s))", promotion.nom(), promotion.effectif());
    std::println("{:=<64}", "");
    std::println("Responsable : {}", responsable.nomComplet());
    for (const auto& ligne : promotion.classement()) {
        std::println("{:>3}. {:<32} {:>6.2f} {}", ligne.rang, ligne.etudiant->nomComplet(),
                     uin::arrondir(ligne.etudiant->moyenne()),
                     uin::libelle(ligne.etudiant->mention()));
    }
}

int main(int argc, char* argv[])
{
    try {
        std::println("UIN-Campus {} - Saisie d'une promotion\n", uin::version());
        uin::Promotion promotion{uin::lireTexteNonVide("Nom de la promotion : ")};
        const int nbUE = uin::lireEntier("Nombre d'UE du semestre (1 a 30) : ", 1, 30);
        std::vector<UEPlanifiee> programme;
        programme.reserve(static_cast<std::size_t>(nbUE));
        for (int i{1}; i <= nbUE; ++i) {
            uin::UE ue = saisirUE(i);
            auto evaluation = saisirModeEvaluation();
            programme.push_back(UEPlanifiee{ue, std::move(evaluation)});
        }
        const int anneeEntree = uin::lireEntier("\nAnnee d'entree (2000 a 2100) : ", 2000, 2100);
        uin::Matricule::Generateur generateur{anneeEntree};
        const int nbEtudiants = uin::lireEntier("\nNombre d'etudiants (1 a 100) : ", 1, 100);
        for (int i{1}; i <= nbEtudiants; ++i) {
            std::println("\nEtudiant {}", i);
            uin::Etudiant etudiant{
                uin::Identite{
                    .matricule = saisirMatricule(generateur),
                    .nom = uin::lireTexteNonVide("  Nom : "),
                    .prenom = uin::lireTexteNonVide("  Prenom : "),
                },
            };
            for (const auto& planifiee : programme) {
                etudiant.enregistrerResultat(planifiee.ue, saisirNoteFinale(planifiee));
            }
            try {
                promotion.inscrire(std::move(etudiant));
            } catch (const std::invalid_argument& e) {
                std::println(std::cerr, " {} - etudiant ignore", e.what());
            }
        }
        std::println("\nResponsable pedagogique");
        const uin::EtatCivil ec1 = saisirEtatCivil();
        const uin::Grade grade = saisirGrade();
        const std::string spec = uin::lireTexteNonVide(" Specialite : ");
        const uin::Enseignant responsable{ec1, grade, spec};

        std::println("\nAgent de scolarite");
        const uin::EtatCivil ec2 = saisirEtatCivil();
        const std::string fonction = uin::lireTexteNonVide(" Fonction : ");
        const uin::Administratif agent{ec2, fonction, "Scolarite"};

        for (const uin::Etudiant& e : promotion.etudiants()) {
            afficherReleve(e, responsable, agent);
        }
        afficherClassement(promotion, responsable);
        std::vector<const uin::Personne*> annuaire;
        annuaire.push_back(&responsable);
        annuaire.push_back(&agent);
        for (const auto& e : promotion.etudiants()) {
            annuaire.push_back(&e);
        }
        afficherAnnuaire(annuaire);
    } catch (const std::exception& e) {
        std::println(std::cerr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
