#include "animaux.hpp"
int main() {
    Chien chien;
    auto operation = creer_methode<void(Animal&)>(
        domaines<domaine<Animal, Chien, Chat>>{}, [](Animal&) {});
    operation(domaine<Animal, Chat, Chien>::preparer(chien));
}
