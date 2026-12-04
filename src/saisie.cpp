
#include "uincampus/saisie.hpp"
#include "uincampus/regles.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

namespace uin {

namespace {

struct EntierLu {
    bool valide{false};
    int valeur{0};
};

struct ReelLu {
    bool valide{false};
    double valeur{0.0};
};

// Convertit une chaîne en entier
[[nodiscard]] EntierLu versEntier(const std::string& texte)
{
    std::istringstream flux{texte};
    int valeur{};
    char reste{};

    const bool valide = (flux >> valeur) && !(flux >> reste);

    return {valide, valeur};
}

// Convertit une chaîne en réel
[[nodiscard]] ReelLu versReel(std::string texte)
{
    for (char& c : texte) {
        if (c == ',') {
            c = '.';
        }
    }

    std::istringstream flux{texte};
    double valeur{};
    char reste{};

    const bool valide = (flux >> valeur) && !(flux >> reste);

    return {valide, valeur};
}

} // namespace

// Lit une ligne au clavier
std::string lireLigne(std::string_view invite)
{
    std::cout << invite;

    std::string ligne;
    std::getline(std::cin, ligne);

    return ligne;
}

// Lit un texte non vide
std::string lireTexteNonVide(std::string_view invite)
{
    while (std::cin) {
        std::string ligne = lireLigne(invite);

        if (ligne.find_first_not_of(" \t") != std::string::npos) {
            return ligne;
        }

        std::cout << "Ce champ est obligatoire.\n";
    }

    return {};
}

// Lit un texte simple
std::string lireTexte(std::string_view invite)
{
    return lireLigne(invite);
}

// Lit un entier compris entre min et max
int lireEntier(std::string_view invite, int min, int max)
{
    while (std::cin) {
        const auto [valide, valeur] = versEntier(lireLigne(invite));

        if (!valide) {
            std::cout << "Saisie invalide : entrez un nombre entier.\n";
        } else if (valeur < min || valeur > max) {
            std::cout << "La valeur doit être comprise entre " << min << " et " << max << ".\n";
        } else {
            return valeur;
        }
    }

    return min;
}

// Lit une note valide
double lireNote(std::string_view invite)
{
    while (std::cin) {
        const auto [valide, note] = versReel(lireLigne(invite));

        if (!valide) {
            std::cout << "Saisie invalide : entrez un nombre "
                         "(ex. 12.5 ou 12,5).\n";
        } else if (!estNoteValide(note)) {
            std::cout << "La note doit être comprise entre " << noteMin << " et " << noteMax
                      << ".\n";
        } else {
            return note;
        }
    }

    return noteMin;
}

} // namespace uin
