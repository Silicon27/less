//
// Created by David Yang on 2025-12-27.
//

#ifndef PACKSUPPORT_HPP
#define PACKSUPPORT_HPP

#include <type_traits>

namespace less {
    // supporting functions for parameter pack manipulations

#include <cstddef>

    template <std::size_t I, typename T, T... Vs>
    consteval T pack_at() {
        static_assert(I < sizeof...(Vs), "index out of bounds");

        constexpr T arr[] = { Vs... };
        return arr[I];
    }

    template <typename T, T... Ts>
    consteval auto pack_to_arr() {
        constexpr auto arr[] = {Ts...};
        return arr;
    }

    template <typename...> struct all_same : std::true_type {};
    template <typename T, typename... Ts> struct all_same<T, Ts...> : std::bool_constant<(... && std::is_same_v<T, Ts>)> {};

    template <typename... Ts> concept homogeneous_pack = all_same<Ts...>::value;

    template <typename... Ts>
    struct pack_type;

    template <typename T, typename... Ts>
    requires (homogeneous_pack<T, Ts...>)
    struct pack_type {
        using type = std::remove_cv_t<std::remove_reference_t<T>>;
    };

    struct empty_pack_t final {
        empty_pack_t() = delete;
    };

    template <>
    struct pack_type<> {
        using type = empty_pack_t;
    };

    template <typename... Ts>
    using pack_type_t = typename pack_type<Ts...>::type;

}

#endif //PACKSUPPORT_HPP
