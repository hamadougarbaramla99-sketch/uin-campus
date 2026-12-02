#include "traceur.hpp"
#include <vector>

int main() {
  // Variante 1
  {
    std::vector<Traceur> v;
    v.push_back(Traceur{"A"});
    v.push_back(Traceur{"B"});
    v.push_back(Traceur{"C"});
  }
  // Variante 2 : même chose, précédée de v.reserve(3);
  // Variante 3
  {
    std::vector<Traceur> v;
    v.emplace_back("A");
    v.emplace_back("B");
    v.emplace_back("C");
  }
  // Variante 4 : variante 3 précédée de v.reserve(3);
  std::println("--- variante 2 ---");
  {
    std::vector<Traceur> v;
    v.reserve(3);
    v.push_back(Traceur{"A"});
    v.push_back(Traceur{"B"});
    v.push_back(Traceur{"C"});
  }

  std::println("---variante 4 ---");
  {
    std::vector<Traceur> v;
    v.reserve(3);
    v.emplace_back("A");
    v.emplace_back("B");
    v.emplace_back("C");
  }
}
