#include "animaux.hpp"
using Animaux = domaine<Animal, Chien>;
int main() {
    const Chien chien;
    auto operation = creer_methode<void(Animal&)>(domaines<Animaux>{}, [](Animal&) {});
    operation(Animaux::preparer(chien));
}
