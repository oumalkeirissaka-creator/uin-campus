#include "uincampus/erreurs.hpp"
#include "uincampus/evaluation.hpp"
#include "uincampus/persistence.hpp"
#include "uincampus/uincampus.hpp"
#include <cstddef>
#include <cstdlib>
#include <filesystem>
#include <format>
#include <iostream>
#include <memory>
#include <optional>
#include <print>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

[[nodiscard]] uin::Matricule saisirMatricule(uin::Matricule::Generateur& generateur)
{
    while (true) {
        const std::string saisie =
            uin::lireTexte(" Matricule (Entrée = attribution automatique) : ");
        if (saisie.empty()) {
            uin::Matricule attribue = generateur.suivant();
            std::println(" -> matricule attribué : {}", attribue);
            return attribue;
        }
        if (uin::Matricule::estValide(saisie)) {
            return uin::Matricule{saisie};
        }
        std::println(" Format attendu : {}-AAAA-NNN (ex. {}-2026-001)", uin::Matricule::prefixe,
                     uin::Matricule::prefixe);
    }
}

[[nodiscard]] std::unique_ptr<uin::ModeEvaluation> saisirModeEvaluation()
{
    std::println(
        " Mode d'évaluation : 1. Examen seul, 2. Contrôle continu + examen, 3. Moyenne de devoirs");
    uin::ParametresEvaluation p;
    switch (uin::lireEntier(" Choix (1 à 3) : ", 1, 3)) {
    case 1:
        p.type = uin::TypeEvaluation::ExamenSeul;
        break;
    case 2:
        p.type = uin::TypeEvaluation::ControleContinuEtExamen;
        p.poidsControleContinu =
            uin::lireEntier(" Poids du contrôle continu en % (10 à 90) : ", 10, 90) / 100.0;
        break;
    default:
        p.type = uin::TypeEvaluation::MoyenneDesDevoirs;
        p.nombreDevoirs = uin::lireEntier(" Nombre de devoirs (2 à 10) : ", 2, 10);
        break;
    }
    return uin::creerModeEvaluation(p);
}

[[nodiscard]] uin::UE saisirUE(int numero)
{
    std::println("\nUE {}", numero);
    std::string code = uin::lireTexteNonVide(" Code : ");
    std::string intitule = uin::lireTexteNonVide(" Intitule : ");
    const int credits = uin::lireEntier(" Credits (1 a 30) : ", 1, 30);
    const int coefficient =
        uin::lireEntier(" Coefficient (1 a 10, 0 = egal aux credits) : ", 0, 10);
    auto evaluation = saisirModeEvaluation(); // std::unique_ptr<ModeEvaluation>

    return uin::UE{std::move(code), std::move(intitule), credits,
                   static_cast<double>(coefficient == 0 ? credits : coefficient),
                   std::move(evaluation)}; // unique_ptr -> shared_ptr<const ...>
}

[[nodiscard]] uin::Note saisirNoteFinale(const uin::UE& ue)
{
    const uin::ModeEvaluation& evaluation = ue.evaluation();
    std::vector<uin::Note> epreuves;
    epreuves.reserve(evaluation.nombreEpreuves());
    for (std::size_t k{0}; k < evaluation.nombreEpreuves(); ++k) {
        epreuves.emplace_back(
            uin::lireNote(std::format(" {} - {} : ", ue.code(), evaluation.libelleEpreuve(k))));
    }
    return ue.noteFinale(epreuves); // loi de Déméter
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

void afficherSignataire(std::string_view role, const uin::Personne& personne)
{
    std::println("{:<26}{} ({})", role, personne.nomComplet(), personne.statut());
}

void afficherAnnuaire(std::span<const uin::Personne* const> personnes)
{
    std::println("\n{:=<64}", "");
    std::println("Annuaire ({} personnes)", personnes.size());
    std::println("{:=<64}", "");
    for (const uin::Personne* p : personnes) {
        std::println("{:<26}{}", p->statut(), p->nomComplet()); // liaison dynamique
    }
}

void afficherReleve(const uin::Etudiant& e, const uin::Enseignant& responsable,
                    const uin::Administratif& agent)
{
    std::println("\n{:=<64}", "");
    std::println("Releve - {} ({})", e.nomComplet(), e.matricule());
    std::println("{:=<64}", "");
    for (const auto& r : e.resultats()) {
        std::println("{:<32} {:>6.2f}", r.ue->intitule(), r.note.valeur());
    }
    std::println("Moyenne : {:.2f} - {}", uin::arrondir(e.moyenne()), uin::libelle(e.mention()));
    afficherSignataire("Visa du responsable :", responsable);
    afficherSignataire("Établi par :", agent);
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

[[nodiscard]] uin::DonneesUIN saisirDonnees()
{
    uin::Promotion promotion{uin::lireTexteNonVide("Nom de la promotion : ")};
    // 1. Programme du semestre (les UE sont partagées entre les étudiants)
    uin::Semestre semestre{uin::lireTexteNonVide("Semestre (ex. B2 Informatique - S3) : ")};
    const int nbUE = uin::lireEntier("Nombre d'UE (1 a 30) : ", 1, 30);
    for (int i{1}; i <= nbUE; ++i) {
        try {
            semestre.ajouterUE(saisirUE(i));
        } catch (const uin::ConflitDonnees& e) {
            std::println(std::cerr, " {} - UE ignoree", e.what());
        } catch (const std::invalid_argument& e) {
            std::println(std::cerr, " {} - UE ignoree", e.what());
        }
    }

    std::println("\nProgramme - {} ({} credits)", semestre.libelle(), semestre.totalCredits());
    for (const auto& ue : semestre.ues()) {
        std::println(" {:<8} {:<30} {:>2} cr. {}", ue->code(), ue->intitule(), ue->credits(),
                     ue->evaluation().description());
    }

    const int anneeEntree = uin::lireEntier("\nAnnee d'entree (2000 a 2100) : ", 2000, 2100);
    uin::Matricule::Generateur generateur{anneeEntree};
    const int nbEtudiants = uin::lireEntier("\nNombre d'etudiants (1 a 100) : ", 1, 100);

    for (int i{1}; i <= nbEtudiants; ++i) {
        std::println("\nEtudiant {}", i);
        uin::Etudiant etudiant{
            uin::Identite{
                .matricule = saisirMatricule(generateur),
                .nom = uin::lireTexteNonVide(" Nom : "),
                .prenom = uin::lireTexteNonVide(" Prenom : "),
            },
        };
        for (const auto& ue : semestre.ues()) {
            etudiant.enregistrerResultat(ue, saisirNoteFinale(*ue));
        }
        try {
            promotion.inscrire(std::move(etudiant));
        } catch (const uin::ConflitDonnees& e) {
            std::println(std::cerr, " {} - etudiant ignore", e.what());
        }
    }

    std::println("\nResponsable pedagogique");
    const uin::EtatCivil ec1 = saisirEtatCivil();
    const uin::Grade grade = saisirGrade();
    const std::string spec = uin::lireTexteNonVide(" Specialite : ");

    std::println("\nAgent de scolarite");
    const uin::EtatCivil ec2 = saisirEtatCivil();
    const std::string fonction = uin::lireTexteNonVide(" Fonction : ");

    return uin::DonneesUIN{
        .semestre = std::move(semestre),
        .promotion = std::move(promotion),
        .responsable = uin::Enseignant{ec1, grade, spec},
        .agent = uin::Administratif{ec2, "Scolarite", fonction},
        .generateur = generateur,
    };
}

void afficherRapports(const uin::DonneesUIN& d)
{
    for (const uin::Etudiant& e : d.promotion.etudiants()) {
        afficherReleve(e, d.responsable, d.agent);
    }
    afficherClassement(d.promotion, d.responsable);

    std::vector<const uin::Personne*> annuaire{&d.responsable, &d.agent};
    for (const uin::Etudiant& e : d.promotion.etudiants()) {
        annuaire.push_back(&e);
    }
    afficherAnnuaire(annuaire);
}

// ---------------------------------------------------------------------------
// Options de la ligne de commande
// ---------------------------------------------------------------------------

enum class Suite { Continuer, Terminer, Erreur };

struct Options {
    std::optional<std::filesystem::path> fichierDonnees;
    std::optional<std::filesystem::path> fichierCsv;
};

void afficherAide()
{
    std::println("Usage : uin-campus [options]");
    std::println("  --aide                 affiche cette aide");
    std::println("  --version              affiche la version");
    std::println("  --donnees FICHIER.json charge ce fichier s'il existe, et y sauvegarde");
    std::println("  --export-csv FICHIER   exporte les notes au format CSV");
}

[[nodiscard]] Suite traiterOptions(std::span<char*> args, Options& options)
{
    for (std::size_t i{1}; i < args.size(); ++i) {
        const std::string_view option{args[i]};
        if (option == "--aide") {
            afficherAide();
            return Suite::Terminer;
        }
        if (option == "--version") {
            std::println("UIN-Campus {}", uin::version());
            return Suite::Terminer;
        }
        if (option == "--donnees" || option == "--export-csv") {
            if (i + 1 >= args.size()) {
                std::println(std::cerr, "L'option {} attend un nom de fichier", option);
                return Suite::Erreur;
            }
            ++i;
            if (option == "--donnees") {
                options.fichierDonnees = std::filesystem::path{args[i]};
            } else {
                options.fichierCsv = std::filesystem::path{args[i]};
            }
            continue;
        }
        std::println(std::cerr, "Option inconnue : {}", option);
        afficherAide();
        return Suite::Erreur;
    }
    return Suite::Continuer;
}

int main(int argc, char* argv[])
{
    try {
        Options options;
        switch (traiterOptions(std::span<char*>{argv, static_cast<std::size_t>(argc)}, options)) {
        case Suite::Terminer:
            return EXIT_SUCCESS;
        case Suite::Erreur:
            return EXIT_FAILURE;
        case Suite::Continuer:
            break;
        }

        std::println("UIN-Campus {}\n", uin::version());

        uin::DonneesUIN donnees =
            (options.fichierDonnees && std::filesystem::exists(*options.fichierDonnees))
                ? uin::charger(*options.fichierDonnees)
                : saisirDonnees();

        afficherRapports(donnees);

        if (options.fichierDonnees) {
            uin::sauvegarder(donnees, *options.fichierDonnees);
            std::println("\nDonnées sauvegardées dans {}", options.fichierDonnees->string());
        }
        if (options.fichierCsv) {
            uin::exporterNotesCsv(donnees.promotion, *options.fichierCsv);
            std::println("Notes exportées dans {}", options.fichierCsv->string());
        }
    } catch (const uin::SaisieInterrompue& e) {
        std::println(std::cerr, "\n{}", e.what());
        return 2;
    } catch (const uin::ErreurUIN& e) {
        std::println(std::cerr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    } catch (const std::exception& e) {
        std::println(std::cerr, "Erreur inattendue : {}", e.what());
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
