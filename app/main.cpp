#include "uincampus/etudiant.hpp"
#include "uincampus/promotion.hpp"
#include "uincampus/uincampus.hpp"
#include <cstdlib>
#include <exception>
#include <format>
#include <print>
#include <span>
#include <string>
#include <string_view>

namespace {
void afficherClassement(const uin::Promotion& promotion)
{
    std::println("\n{:=<64}", "");
    std::println("Classement — {} ({} étudiant(s))", promotion.nom(), promotion.effectif());
    std::println("{:=<64}", "");
    int rang{1};
    for (const uin::Etudiant e : promotion.classement()) {
        std::println("{:>3}. {:<32} {:>6.2f} {}", rang++, e.nomComplet(),
                     uin::arrondir(e.moyenne()), uin::libelle(e.mention()));
    }
}
int main(int argc, char* argv[])
{
    // traitement des options : inchangé
    try {
        std::println("UIN-Campus {} — Saisie d'une promotion\n", uin::version());
        uin::Promotion promotion{uin::lireTexteNonVide("Nom de la promotion : ")};
        // 1. Les UE du semestre, saisies une seule fois
        const int nbUE = uin::lireEntier("Nombre d'UE du semestre (1 à 30) : ", 1, 30);
        std::vector<uin::UE> ues;
        ues.reserve(static_cast<std::size_t>(nbUE));
        for (int i{1}; i <= nbUE; ++i) {
            ues.push_back(saisirUE(i));
            // temporaire : déplacé dans le vecteur
        }
        // 2. Les étudiants et leurs notes
        const int nbEtudiants = uin::lireEntier("\nNombre d'étudiants (1 à 100) : ", 1, 100);
        for (int i{1}; i <= nbEtudiants; ++i) {
            std::println("\nÉtudiant {}", i);
            uin::Etudiant etudiant{{
                .matricule = uin::lireTexteNonVide(" Matricule : "),
                .nom = uin::lireTexteNonVide(" Nom : "),
                .prenom = uin::lireTexteNonVide("Prénom : "),
            }};
            for (const uin::UE& ue : ues) {
                const double note = uin::lireNote(std::format("Note en {} : ", ue.code()));
                etudiant.enregistrerResultat(ue, uin::Note{note});
                // ue nommée : copiée
            }
            try {
                promotion.inscrire(std::move(etudiant));
                // transfert dans la promotion
            } catch (const std::invalid_argument& e) {
                std::println(stderr, " {} — étudiant ignoré", e.what());
            }
        }
        // 3. Relevés individuels et classement
        for (const uin::Etudiant& e : promotion.etudiants()) {
            afficherReleve(e);
        }
        afficherClassement(promotion);
    } catch (const std::exception& e) {
        std::println(stderr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
