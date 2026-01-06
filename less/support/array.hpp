//
// Created by David Yang on 2025-12-28.
//

#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <type_traits>

namespace less {
    /// Compile time array
    template <typename T, T... Ts>
    struct array {
        // It is non-permissible for members to manipulate values, any
        // operative function that manipulates values must create a new type
        constexpr static inline T values[] = {Ts...};
        constexpr static inline std::size_t size = sizeof...(Ts);

        using value_type = T;

        template <int I>
        consteval static inline T& at() {
            static_assert(I < size, "index out of bounds");
            static_assert(I >= 0, "negative index");
            return values[I];
        }
    };

    template <typename Arr1, typename Arr2>
    struct append;

    template <typename A1, typename A2>
    requires (std::is_same_v<typename A1::value_type, typename A2::value_type>)
    struct append <A1, A2> {

        using value_type = A1::value_type;

        using type = decltype(
            []<value_type... Vs1, value_type... Vs2>(array<value_type, Vs1...>, array<value_type, Vs2...>)
            -> array<value_type, Vs1..., Vs2...>
            { return {}; }(A1{}, A2{})
            );
    };
}

#endif //ARRAY_HPP
