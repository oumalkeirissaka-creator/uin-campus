#pragma once
#include <string>
namespace uin {
class UE {
  public:
    UE(std::string code, std::string intitule, int credits, double coefficient);
    UE(std::string code, std::string intitule, int credits);
    [[nodiscard]] const std::string& code() const { return code_; }
    [[nodiscard]] const std::string& intitule() const { return intitule_; }
    [[nodiscard]] int credits() const { return credits_; }
    [[nodiscard]] double coefficient() const { return coefficient_; }

  private:
    std::string code_;
    std::string intitule_;
    int credits_;
    double coefficient_;
};
} // namespace uin
