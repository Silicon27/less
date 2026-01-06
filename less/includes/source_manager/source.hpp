//
// Created by David Yang on 2026-01-02.
//

#ifndef SOURCE_HPP
#define SOURCE_HPP

#include <support/string.hpp>

// DO NOT ATTEMPT MODIFICATION, ALTERATION OR MALFORMATION OF THIS FILE.
// LINE SPACING, AND LINE COUNT ARE SENSITIVE, AND MODIFICATION OF SUCH MAY RESULT
// IN UNINTENDED BEHAVIOR.

// THIS FILE IS MEANT TO BE DIRECTLY MODIFIED BY THE CLI.

/// File to be modified after source extraction.
///
/// The only step in the whole pipeline that involves runtime computation should be source extraction (part of the CLI).
/// Source extraction does not parse, modify, or compute values, however, it is its job to combine
/// and bundle all acquired sources, thereafter modifying this file's global string variable.
///
/// Simply put, the actual frontend CLI would insert, and thereby meta-program code into this file. (source-to-source metaprogramming)
/// The CLI would then compile this file alongside all other components of the compiler-interpreter
/// with cmake.

namespace less {

    using Source =
        less::make_string_literal_t<>;
    using Options =
        // we need to implement a compile time version of variant, or just store it as a map linke to arrays
    using Flags =
        // flag map
}

#endif //SOURCE_HPP
