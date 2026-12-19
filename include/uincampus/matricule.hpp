#include <compare>
#include <format>
#include <iosfwd>
#pragma once
#include <string>
#include <string_view>

namespace uin {

class Matricule {
  public:
    static constexpr std::string_view prefixe = "UIN";
    static constexpr int numeroMax = 999;

    class Generateur {
      public:
        Generateur(int annee, int dernierNumero = 0);
        Matricule suivant();
        [[nodiscard]] int annee() const noexcept { return annee_; }
        [[nodiscard]] int dernierNumero() const noexcept { return dernierNumero_; }

      private:
        int annee_;
        int dernierNumero_;
    };

    Matricule(std::string texte);

    [[nodiscard]] static bool estValide(std::string_view texte);
    [[nodiscard]] int annee() const;
    [[nodiscard]] int numero() const;
    [[nodiscard]] const std::string& texte() const { return texte_; }
    friend auto operator<=>(const Matricule&, const Matricule&) = default;
    friend bool operator==(const Matricule&, const Matricule&) = default;
    friend std::ostream& operator<<(std::ostream& flux, const Matricule& matricule);

  private:
    std::string texte_;
};

} // namespace uin
template <> struct std::formatter<uin::Matricule> : std::formatter<std::string> {
    auto format(const uin::Matricule& matricule, std::format_context& ctx) const
    {
        return std::formatter<std::string>::format(matricule.texte(), ctx);
    }
};
