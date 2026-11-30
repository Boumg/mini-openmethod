#include "animaux.hpp"

struct Chiot final : Chien {
    constexpr ~Chiot() override;
};
constexpr Chiot::~Chiot() = default;
using Animaux = domaine<Animal, Chien, Chat>;
constexpr Chiot chiot;
constexpr const Animal& animal = chiot;

using AvecChiot = domaine<Animal, Chien, Chiot>;
constexpr auto connu = AvecChiot::preparer(animal);
static_assert(&connu.objet() == &chiot && connu.indice() == 1);

constexpr auto prepare = Animaux::preparer(animal);
int main() {}
