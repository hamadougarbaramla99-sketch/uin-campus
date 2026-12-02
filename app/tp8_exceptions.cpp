#include "traceur.hpp"
#include <stdexcept>
class Fragile {
public:
  explicit Fragile(bool echouer) : premier_{"premier"}, second_{"second"} {
    if (echouer) {
      throw std::runtime_error("échec du constructeur");
    }
  }
  ~Fragile() { std::println(" corps du destructeur de Fragile"); }

private:
  Traceur premier_;
  Traceur second_;
};
int main() {
  try {
    Fragile f{false};
  } catch (const std::exception &e) {
    std::println("exception : {}", e.what());
  }
}
