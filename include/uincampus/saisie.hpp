#pragma once
#include <string>
#include <string_view>
namespace uin {
std::string lireTexte(std::string_view invite);
int lireEntier(std::string_view invite, int min, int max);
double lireNote(std::string_view invite);
/// Lit une ligne non vide (espaces seuls refusés).
std::string lireTexteNonVide(std::string_view invite);
} // namespace uin
