#include "animaux.hpp"
using Animaux = domaine<Animal, Chien>;
int main() { (void)Animaux::preparer_constante<const Chien&>(Chien{}); }
