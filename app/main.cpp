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
            uin::lireTexte(" Matricule (Entrée = attribution automatique) : ");
        if (saisie.empty()) {
            uin::Matricule attribue = generateur.suivant();
            std::println(" → matricule attribué : {}", attribue.texte());
            return attribue;
        }
        if (uin::Matricule::estValide(saisie)) {
            return uin::Matricule{saisie};
        }
        std::println(" Format attendu : {}-AAAA-NNN (ex. {}-2026-001)", uin::Matricule::prefixe,
                     uin::Matricule::prefixe);
    }
}
void afficherClassement(const uin::Promotion& promotion)
{
    std::println("\n{:=<64}", "");
    std::println("Classement — {} ({} étudiant(s))", promotion.nom(), promotion.effectif());
    std::println("{:=<64}", "");
    for (const auto& [rang, etudiant] : promotion.classement()) {
        std::println("{:>3}. {:<32} {:>6.2f} {}", rang, etudiant->nomComplet(),
                     uin::arrondir(etudiant->moyenne()), uin::libelle(etudiant->mention()));
    }
}

int main(int argc, char* argv[])
{
    try {
        std::println("UIN-Campus {} - Saisie d'une promotion\n", uin::version());
        uin::Promotion promotion{uin::lireTexteNonVide("Nom de la promotion : ")};
        const int nbUE = uin::lireEntier("Nombre d'UE du semestre (1 a 30) : ", 1, 30);
        std::vector<uin::UE> ues;
        ues.reserve(static_cast<std::size_t>(nbUE));
        for (int i{1}; i <= nbUE; ++i) {
            ues.push_back(saisirUE(i));
        }
        const int annee = uin::lireEntier("Année d'inscription (2000 à 2100) : ", 2000, 2100);
        uin::Matricule::Generateur generateur{annee};
        // ...
        for (int i{1}; i <= nbEtudiants; ++i) {
            std::println("\nÉtudiant {}", i);
            uin::Etudiant etudiant{{
                .matricule = saisirMatricule(generateur),
                .nom = uin::lireTexteNonVide(" Nom : "),
                .prenom = uin::lireTexteNonVide(" Prénom : "),
            }};
            // ... saisie des notes et inscription : inchangées
        }
        for (const uin::UE& ue : ues) {
            const double note = uin::lireNote(std::format(" Note en {} : ", ue.code()));
            etudiant.enregistrerResultat(ue, uin::Note{note});
        }
        try {
            promotion.inscrire(std::move(etudiant));
        } catch (const std::invalid_argument& e) {
            std::println(std::cerr, " {} - etudiant ignore", e.what());
        }
    }
    for (const uin::Etudiant& e : promotion.etudiants()) {
        afficherReleve(e);
    }
    afficherClassement(promotion);
}
catch (const std::exception& e)
{
    std::println(std::cerr, "Erreur : {}", e.what());
    return EXIT_FAILURE;
}
return EXIT_SUCCESS;
}
