#pragma once
#include <mco/base_types.hpp>

/// helper which converts a lba value to a proper offset.
constexpr u64 lbaToOffset(u32 lba) {
	return static_cast<u64>(lba) * 0x800;
}

///
struct VCArchiveHeader {
	u32 fileCount;
	u32 hasSubarchiveNameTable; // TODO
	u32 subarchiveCount;
	u32 subarchiveSplitSize;
	u32 unkn1;
	u32 unk2;
	u32 unk3;

	u8 padding[0x80];
};

struct VCArchiveTocEntry {
	u32 hash;
	u32 size;
	u32 lba;

	constexpr auto offset() const {
		return lbaToOffset(lba);
	}
};

// make sure these are the correct size
mcoAssertSize(VCArchiveHeader, 0x9c);
mcoAssertSize(VCArchiveTocEntry, 0xc);
