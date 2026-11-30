#pragma once
#include <mini_openmethod/detail/traits.hpp>
#include <mini_openmethod/reference_preparee.hpp>
#include <utility>

/** @file Preparation de references independamment d'une methode. */
namespace mini_openmethod {
/** Domaine ferme : la racine est explicite et l'ordre des types fixe leurs indices. */
template<class Racine, class... Types>
struct domaine {
    using liste = liste_types<Types...>;

private:
    using traits = detail::traits_liste<liste>;
    static_assert(std::same_as<Racine, std::remove_cvref_t<Racine>>
                  && std::is_polymorphic_v<Racine>,
                  "La racine du domaine doit etre une classe polymorphe non qualifiee");
    static_assert(traits::template valide<Racine>,
                  "Domaine invalide : types uniques, non qualifies, publics et non ambigus requis");
    template<class Signature, class Domaines, class... Fonctions> friend class methode;

    template<bool Modifiable, class Objet>
    [[nodiscard]] static constexpr reference_preparee<Racine, liste, Modifiable>
    preparer_avec_acces(Objet&& objet) {
        using Reference = reference_preparee<Racine, liste, Modifiable>;
        using RacineQualifiee = std::conditional_t<Modifiable, Racine, const Racine>;
        using Source = std::remove_reference_t<Objet>;
        static_assert(std::is_lvalue_reference_v<Objet>,
                      "La preparation exige un objet persistant, pas un temporaire");
        constexpr bool compatible = std::is_convertible_v<Source*, RacineQualifiee*>;
        static_assert(compatible,
                      "Objet incompatible avec la racine ou la qualification const de cette position");
        if constexpr (std::is_lvalue_reference_v<Objet> && compatible) {
            using Type = std::remove_cv_t<Source>;
            if constexpr (std::is_final_v<Type>) {
                constexpr auto indice = traits::template position<Type>;
                if constexpr (indice < traits::taille)
                    return Reference(objet, indice);
                else
                    throw type_inconnu{};
            } else {
                if consteval {
                    return Reference(objet, traits::indice_constant(typeid(objet)));
                } else {
                    return Reference(objet, traits::indice(typeid(objet)));
                }
            }
        }
    }

public:
    /** Prepare un lvalue en conservant ses droits d'acces. */
    template<class Objet>
    [[nodiscard]] static constexpr auto preparer(Objet&& objet) {
        return preparer_avec_acces<!std::is_const_v<std::remove_reference_t<Objet>>>(
            std::forward<Objet>(objet));
    }

    // Un Objet explicite peut produire un parametre const T&. Cette surcharge
    // intercepte les rvalues qui se lieraient autrement a cette reference.
    template<class Objet>
        requires std::is_lvalue_reference_v<Objet>
    static constexpr void preparer(std::remove_reference_t<Objet>&& objet) {
        (void)preparer(std::move(objet));
    }

    /** Prepare un lvalue avec les seuls droits de lecture. */
    template<class Objet>
    [[nodiscard]] static constexpr auto preparer_constante(Objet&& objet) {
        return preparer_avec_acces<false>(std::forward<Objet>(objet));
    }

    template<class Objet>
        requires std::is_lvalue_reference_v<Objet>
    static constexpr void preparer_constante(std::remove_reference_t<Objet>&& objet) {
        (void)preparer_constante(std::move(objet));
    }

    /** Indice garanti par un type concret final, sans objet ni identification RTTI. */
    template<class Type>
    [[nodiscard]] static consteval std::size_t indice_statique() {
        using Concret = std::remove_cv_t<Type>;
        static_assert(!std::is_volatile_v<Type> && std::derived_from<Concret, Racine>,
                      "Type incompatible avec la racine ou la qualification du domaine");
        static_assert(std::is_final_v<Concret>, "Un type final est requis pour garantir l'indice statique");
        constexpr auto indice = traits::template position<Concret>;
        static_assert(indice < traits::taille, "Type absent de la liste ordonnee du domaine");
        return indice;
    }
};

namespace detail {
template<class Racine, class Liste> struct convertir_en_domaine;
template<class Racine, class... Types>
struct convertir_en_domaine<Racine, liste_types<Types...>> {
    using type = domaine<Racine, Types...>;
};
template<class Racine, class Liste>
using domaine_explicite = typename convertir_en_domaine<Racine, Liste>::type;
} // namespace detail
} // namespace mini_openmethod
