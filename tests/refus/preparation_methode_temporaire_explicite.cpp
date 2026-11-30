#include "animaux.hpp"
struct Chiot final : Chien {};
int main() {
    auto lire = creer_methode<void(const Animal&)>(
        domaines<liste_types<Chien, Chiot>>{}, [](const Animal&) {});
    (void)lire.preparer<0, const Chien&>(Chiot{});
}
