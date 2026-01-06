//
// Created by David Yang on 2025-12-27.
//

#ifndef PACKSUPPORT_HPP
#define PACKSUPPORT_HPP

#include <type_traits>
#include <cstddef>


namespace less {
    // supporting functions for parameter pack manipulations
    struct empty_pack_t final {
        empty_pack_t() = delete;
    };

    template <typename T, T... Ts>
    consteval auto pack_to_arr() {
        constexpr auto arr[] = {Ts...};
        return arr;
    }

    template <typename...> struct all_same : std::true_type {};
    template <typename T, typename... Ts> struct all_same<T, Ts...> : std::bool_constant<(... && std::is_same_v<T, Ts>)> {};

    template <typename... Ts> concept homogeneous_pack = all_same<Ts...>::value;

    // Homogeneous value-type pack
    template <auto... Vs>
    struct homogeneous_value_type_pack_helper {
        static constexpr bool value = (all_same<decltype(Vs)...>::value);
    };

    template <auto... Vs> concept homogeneous_value_type_pack = homogeneous_value_type_pack_helper<Vs...>::value;

    template <auto...> struct all_same_value : std::true_type {};
    template <auto V, auto... Vs> struct all_same_value<V, Vs...> : std::bool_constant<((Vs == V) && ...)> {};

    template <auto... Vs> concept homogeneous_value_pack = all_same_value<Vs...>::value;

    template <typename... Ts>
    struct pack_type;

    template <typename T, typename... Ts>
    requires (homogeneous_pack<T, Ts...>)
    struct pack_type<T, Ts...> {
        using type = std::remove_cv_t<std::remove_reference_t<T>>;
    };

    template <>
    struct pack_type<> {
        using type = empty_pack_t;
    };

    template <typename... Ts>
    using pack_type_t = pack_type<Ts...>::type;

    template <auto... Vs>
    struct pack_value_type;

    template <auto V, auto... Vs>
    requires (homogeneous_value_type_pack<V, Vs...>)
    struct pack_value_type<V, Vs...> {
        using type = decltype(V);
    };

    template <>
    struct pack_value_type<> {
        using type = empty_pack_t;
    };

    template <auto... Vs>
    using pack_value_type_t = pack_value_type<Vs...>::type;


    template <std::size_t I, auto... Vs>
    requires (homogeneous_value_type_pack<Vs...>)
    consteval pack_value_type_t<Vs...> pack_at() {
        using value_type = pack_value_type_t<Vs...>;

        static_assert(I < sizeof...(Vs), "index out of bounds");

        constexpr value_type arr[] = { Vs... };
        return arr[I];
    }

    template <typename T, T... Values>
    consteval std::size_t pack_index_of(T Key) {
        T arr[] = {Values...};
        for (std::size_t i = 0; i < sizeof...(Values); ++i) {
            if (arr[i] == Key) return i;
        }
        throw "key not found";
    }
}

#endif //PACKSUPPORT_HPP
