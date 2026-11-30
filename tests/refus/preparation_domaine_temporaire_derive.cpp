#include "animaux.hpp"
struct Chiot final : Chien {};
using Animaux = domaine<Animal, Chien, Chiot>;
int main() { (void)Animaux::preparer_constante<const Chien&>(Chiot{}); }
