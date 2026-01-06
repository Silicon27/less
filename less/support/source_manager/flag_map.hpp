//
// Created by David Yang on 2026-01-03.
//

#ifndef FLAG_MAP_HPP
#define FLAG_MAP_HPP

#include <cstddef>
#include <type_traits>
#include <support/array.hpp>

#include <support/packsupport.hpp>

namespace less {

    template <typename KTp, KTp... Ks>
    struct Flag_Map {
        using Key_Array_t = array<KTp, Ks...>;

        template <bool... Bs>
        struct Value {
            static_assert(sizeof...(Bs) == sizeof...(Ks), "Value count must match key count");

            using Value_Array_t = array<bool, Bs...>;

            static consteval bool at(KTp k) {
                constexpr bool vals[] = {Bs...};
                return vals[pack_index_of<KTp, Ks...>(k)];
            }

            static constexpr std::size_t size = sizeof...(Bs);
        };
    };

}

#endif //FLAG_MAP_HPP
