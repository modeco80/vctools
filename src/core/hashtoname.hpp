#pragma once

#include <mco/base_types.hpp>
#include <core/hashtoname_table.hpp>
#include <optional>

namespace vc {

    class HashBruteforce {
    public:
        virtual ~HashBruteforce() = default;
        /// Tries to bruteforce.
        virtual std::optional<std::string> tryBruteforce(u32 hash) = 0;
    };

    /// Uses a hash lookup table and optional additional brute forcing to turn an
    /// input hash into a plaintext file name.
    std::optional<std::string> hashFindName(u32 hash, const HashNameTable& table, HashBruteforce* bruteforcer);

}
