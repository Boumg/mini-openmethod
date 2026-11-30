#include "animaux.hpp"
struct Chiot final : Chien {
    constexpr ~Chiot() override;
};
constexpr Chiot::~Chiot() = default;
using Animaux = domaine<Animal, Chiot>;

consteval auto preparer_animal() {
    Chiot chiot;
    return Animaux::preparer(chiot);
}

constexpr auto prepare = preparer_animal();
int main() {}
