#pragma once
#include <mco/base_types.hpp>

namespace vc::archive::lastgen {

	/// helper which converts a lba value to a proper offset.
	constexpr u64 lbaToOffset(u32 lba) {
		return static_cast<u64>(lba) * 0x800;
	}

	/// Archive header.
	struct ArchiveHeader {
		u32 fileCount;

		u32 hasSubarchiveNameTable; // TODO

		/// The amount of subarchive files.
		/// This directly cooresponds to the amount of 0/1/2/3 etc files in the
		/// VCDATA/ folder.
		u32 subarchiveCount;

		/// How many bytes are the subarchive files split by?
		u32 subarchiveSplitSize;

		u32 unkn1;
		u32 unk2;
		u32 unk3;

		u8 padding[0x80];
	};

	/// TOC entry structure.
	struct ArchiveTocEntry {
		u32 hash;
		u32 size;
		u32 lba;

		constexpr auto offset() const {
			return lbaToOffset(lba);
		}
	};

	// make sure these are the correct size
	mcoAssertSize(ArchiveHeader, 0x9c);
	mcoAssertSize(ArchiveTocEntry, 0xc);

} // namespace vc::ps2
