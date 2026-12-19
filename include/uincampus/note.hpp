#include <compare>
#include <format>
#include <iosfwd>
#pragma once
#include "uincampus/regles.hpp"
namespace uin {
class Note {
  public:
    explicit Note(double valeur);
    [[nodiscard]] static Note depuisBareme(double valeur, double bareme);
    [[nodiscard]] double valeur() const { return valeur_; }
    [[nodiscard]] bool estValidante() const { return valeur_ >= seuilValidation; }
    [[nodiscard]] Mention mention() const { return mentionPour(valeur_); }
    friend auto operator<=>(const Note&, const Note&) = default;
    friend std::ostream& operator<<(std::ostream& flux, const Note& note);

  private:
    double valeur_;
};
inline namespace litteraux {
constexpr Note operator""_note(long double valeur)
{
    return Note{static_cast<double>(valeur)};
}
} // namespace litteraux
} // namespace uin
