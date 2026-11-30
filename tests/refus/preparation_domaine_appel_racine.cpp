#include "animaux.hpp"
int main() {
    Chien chien;
    auto operation = creer_methode<void(Animal&)>(domaines<domaine<Animal, Chien>>{}, [](Animal&) {});
    operation(domaine<Chien, Chien>::preparer(chien));
}
