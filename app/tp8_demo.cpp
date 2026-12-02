#include "traceur.hpp"
#include <memory>
class Salle {
public:
  Salle() : tableau_{"tableau"}, projecteur_{"projecteur"} {
    std::println("Salle prête");
  }
  ~Salle() { std::println("Salle fermée"); }

private:
  Traceur tableau_;
  Traceur projecteur_;
};
int main() {
  Salle s;
  const Traceur &ref = Traceur{"prolonge"};
  std::println("cours");
  auto p = std::make_unique<Traceur>("dynamique");
}
