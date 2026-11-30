#include "animaux.hpp"
struct Autre final {};
using Animaux = domaine<Animal, Chien>;
static_assert(Animaux::indice_statique<Autre>() == 0);
int main() {}
