#include <core/hashtoname.hpp>
#include <core/vc_crc32.hpp>

namespace vc {

	std::optional<std::string> hashFindName(u32 hash, const HashNameTable& table, HashBruteforce* bruteforcer) {
		// First look through the hash lookup table.
		for(auto i = 0; i < table.tableLength; ++i) {
			if(table.pTable[i].hash == hash) {
				return std::string(table.pTable[i].nameView());
			}
		}

		// Try brute-forcing if it was specified.
		if(bruteforcer) {
			if(auto value = bruteforcer->tryBruteforce(hash); value)
				return value;
		}

		// Well, we tried.
		return std::nullopt;
	}

} // namespace vc
