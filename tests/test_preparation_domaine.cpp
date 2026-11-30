#include <mini_openmethod/domaine.hpp>
#include <mini_openmethod/methode.hpp>
#include <doctest/doctest.h>

namespace {
using namespace mini_openmethod;

struct Animal {
    constexpr virtual ~Animal() = default;
    int energie = 0;
};
struct Chien : Animal {};
struct Chiot final : Chien {
    constexpr ~Chiot() override;
};
constexpr Chiot::~Chiot() = default;
struct AutreBase { virtual ~AutreBase() = default; };
struct Chat final : AutreBase, virtual Animal {};
using Animaux = domaine<Animal, Chien, Chiot, Chat>;
using AnimauxInverses = domaine<Animal, Chat, Chiot, Chien>;
using Liste = liste_types<Chien, Chiot, Chat>;

static_assert(Animaux::indice_statique<Chiot>() == 1);
static_assert(Animaux::indice_statique<const Chat>() == 2);
static_assert(AnimauxInverses::indice_statique<Chat>() == 0);
static_assert(std::same_as<decltype(Animaux::preparer(std::declval<Chiot&>())),
                           reference_preparee<Animal, Liste, true>>);
static_assert(std::same_as<decltype(Animaux::preparer(std::declval<const Animal&>())),
                           reference_preparee<Animal, Liste>>);
static_assert(!std::is_convertible_v<reference_preparee<Animal, Liste>,
                                     reference_preparee<Animal, Liste, true>>);

constexpr Chiot chiot_constant;
constexpr auto prepare_constant = Animaux::preparer(chiot_constant);
static_assert(&prepare_constant.objet() == &chiot_constant);
static_assert(prepare_constant.indice() == Animaux::indice_statique<Chiot>());

consteval auto preparer_en_evaluation_immediate() {
    // La reference non finale doit encore identifier le type exact en evaluation constante.
    const Chien& chien = chiot_constant;
    return Animaux::preparer(chien);
}
constexpr auto prepare_immediat = preparer_en_evaluation_immediate();
static_assert(&prepare_immediat.objet() == &chiot_constant);
static_assert(prepare_immediat.indice() == Animaux::indice_statique<Chiot>());

Chiot chiot_statique;
constexpr auto prepare_modifiable = Animaux::preparer(chiot_statique);
constexpr reference_preparee<Animal, Liste> prepare_lecture = prepare_modifiable;
static_assert(&prepare_lecture.objet() == &chiot_statique);
static_assert(prepare_lecture.indice() == prepare_modifiable.indice());

Animal& obtenir_animal(Animal& animal) { return animal; }
} // namespace

TEST_CASE("Un domaine prepare avant les methodes et conserve l'identite de l'objet") {
    Chiot chiot;
    const auto prepare = Animaux::preparer(chiot);
    CHECK(prepare.indice() == Animaux::indice_statique<Chiot>());
    CHECK(&prepare.objet() == &chiot);

    {
        auto nourrir = creer_methode<void(Animal&, int)>(
            domaines<Animaux, argument_ordinaire>{},
            [facteur = 2](Animal& animal, int portion) { animal.energie += facteur * portion; });
        auto methode_deplacee = std::move(nourrir);
        methode_deplacee(prepare, 3);
        const auto prepare_par_methode = methode_deplacee.preparer(chiot);
        static_assert(std::same_as<decltype(prepare), decltype(prepare_par_methode)>);
        CHECK(&prepare_par_methode.objet() == &prepare.objet());
    }

    int lectures = 0;
    auto lire = creer_methode<int(const Animal&)>(
        domaines<Liste>{}, [&lectures](const Animal& animal) {
            ++lectures;
            return animal.energie;
        });
    CHECK(lire(prepare) == 6);
    prepare.objet().energie = 9;
    CHECK(lire(Animaux::preparer_constante(chiot)) == 9);
    CHECK(lectures == 2);
}

TEST_CASE("Deux references du domaine se combinent avec des arguments ordinaires variables") {
    Chiot chiot;
    Chat chat;
    Chien& chien = chiot;
    const auto premier = Animaux::preparer(chien);
    const auto second = Animaux::preparer(chat);
    const auto lecture = Animaux::preparer(std::as_const(chien));
    CHECK(&second.objet() == static_cast<Animal*>(&chat));
    CHECK(second.indice() == Animaux::indice_statique<Chat>());
    CHECK(premier.indice() == Animaux::indice_statique<Chiot>());
    CHECK(lecture.indice() == premier.indice());

    auto jouer = creer_methode<int(int, Animal&, const Animal&, int&)>(
        domaines<argument_ordinaire, Animaux, Liste, argument_ordinaire>{},
        [](int portion, Animal&, const Animal&, int& total) { return total += portion; },
        [](int portion, Chiot& cible, const Chat& source, int& total) {
            cible.energie += portion + source.energie;
            return total += cible.energie;
        });
    chat.energie = 2;
    int total = 0;
    CHECK(jouer(3, premier, second, total) == 5);
    CHECK(jouer(6, second, lecture, total) == 11);
    CHECK(jouer(1, premier, second, total) == 19);
    CHECK(chiot.energie == 8);
}

TEST_CASE("La preparation dynamique reconnait le descendant exact ou le rejette") {
    using SansChiot = domaine<Animal, Chien, Chat>;
    Chiot chiot;
    Chien& chien = chiot;
    CHECK(Animaux::preparer(obtenir_animal(chien)).indice() == Animaux::indice_statique<Chiot>());
    CHECK(Animaux::preparer(chien).indice() == Animaux::indice_statique<Chiot>());
    CHECK_THROWS_AS((void)SansChiot::preparer(chien), type_inconnu);
    CHECK_THROWS_AS((void)SansChiot::preparer(chiot), type_inconnu);
    auto lire = creer_methode<int(const Animal&)>(
        domaines<liste_types<Chien, Chat>>{}, [](const Animal& animal) { return animal.energie; });
    CHECK_THROWS_AS((void)lire.preparer(chiot), type_inconnu);
}

TEST_CASE("Un type de reference explicite accepte une lvalue constante") {
    const Chiot chiot;
    const auto prepare = Animaux::preparer<const Chien&>(chiot);
    const auto lecture = Animaux::preparer_constante<const Chien&>(chiot);
    auto lire = creer_methode<int(const Animal&)>(
        domaines<Liste>{}, [](const Animal& animal) { return animal.energie; });
    const auto par_methode = lire.preparer<0, const Chien&>(chiot);
    CHECK(&prepare.objet() == &chiot);
    CHECK(&lecture.objet() == &chiot);
    CHECK(&par_methode.objet() == &chiot);
    CHECK(prepare.indice() == Animaux::indice_statique<Chiot>());
    CHECK(lecture.indice() == prepare.indice());
    CHECK(par_methode.indice() == prepare.indice());
}
