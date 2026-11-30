#include "animaux.hpp"
int main() {
    (void)creer_methode<void(Animal&)>(domaines<domaine<Chien, Chien>>{}, [](Chien&) {});
}
