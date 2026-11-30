#include "animaux.hpp"
using Animaux = domaine<Animal, Chien>;
int main() { (void)Animaux::preparer<const Chien&>(Chien{}); }
