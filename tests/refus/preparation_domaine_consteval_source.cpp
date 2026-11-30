#include "animaux.hpp"
using Animaux = domaine<Animal, Chien, Chat>;

Chien chien;
Animal& obtenir_animal() { return chien; }

consteval auto preparer_animal() { return Animaux::preparer(obtenir_animal()); }

constexpr auto prepare = preparer_animal();
int main() {}
