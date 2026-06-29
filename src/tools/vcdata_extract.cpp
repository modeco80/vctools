//! Extraction tool for lastgen Visual Concepts games
//! (NHL2k8 oriented, but could be probably adapted easily)
//!
//! Usage:
//! Concatenate the 0-1-2-3 etc files in VCDATA/ into one file.
//! Then run this tool with the path to the concatenated file.
#include <archive/lastgen/reader.hpp>
#include <mco/io/file_stream.hpp>

int main(int argc, char** argv) {
	if(argc != 2) {
		printf(
		"You need to specify a path to the archive for me to extract!\n"
		"Usage: %s [path to concatenated vcdata archive]\n",
		argv[0]);
		return 1;
	}

	auto fs = mco::FileStream::open(argv[1], mco::FileStream::Read);

	vc::archive::lastgen::ArchiveReader reader(fs);
	if(!reader.init(vc::archive::lastgen::HashNameTable_nhl2k8_ps2, vc::archive::lastgen::nhlk8_ps2Bruteforce())) {
		printf("Failure to initalize reader\n");
		return 1;
	}

	for(auto& tocent : reader.getToc()) {
		// printf(" %s (%08x) - Offset %lu Size %u\n", reader.getFilenameForEnt(tocent).c_str(), tocent.hash, tocent.offset(), tocent.size);
		reader.dumpFile(tocent);
	}

	return 0;
}
