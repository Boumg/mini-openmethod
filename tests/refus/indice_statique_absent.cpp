#include "animaux.hpp"
struct Chiot final : Chien {};
using Animaux = domaine<Animal, Chien>;
static_assert(Animaux::indice_statique<Chiot>() == 0);
int main() {}
