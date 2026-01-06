#include <iostream>
#include <support/source_manager/flag_map.hpp>

int main () {
    using My_Map = less::Flag_Map<char, 'a', 'b', 'c'>;
    using My_Map_v = My_Map::Value<true, false, true>;
    using My_Map_v2 = My_Map::Value<true, false, false>;

    static_assert(My_Map_v::at('a') == true, "Expected 'a' to be true");
    static_assert(My_Map_v2::at('c') == false, "Expected 'c' to be false");
}