#include "animaux.hpp"
int main() {
    Chien chien;
    (void)reference_preparee<Animal, liste_types<Chien>, true>{chien, 42};
}
