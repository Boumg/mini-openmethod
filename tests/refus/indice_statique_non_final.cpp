#include "animaux.hpp"
using Animaux = domaine<Animal, Chien>;
static_assert(Animaux::indice_statique<Chien>() == 0);
int main() {}
