#include "animaux.hpp"
struct Chiot final : Chien {};
using Animaux = domaine<Animal, Chiot>;
static_assert(Animaux::indice_statique<volatile Chiot>() == 0);
int main() {}
