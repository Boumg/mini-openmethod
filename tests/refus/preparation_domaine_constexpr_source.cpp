#include "animaux.hpp"
using Animaux = domaine<Animal, Chien, Chat>;

Chien chien;
Animal& obtenir_animal() { return chien; }

constexpr auto prepare = Animaux::preparer(obtenir_animal());
int main() {}
