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
    template <template <typename...> class K, typename... T> // TODO change T to NTTP and change logic overall
    requires (homogeneous_pack<T...> && std::is_same_v<array<pack_type_t<T...>, T...>, K<T...>>)
    struct Flag_Map {

    };
}

#endif //FLAG_MAP_HPP
