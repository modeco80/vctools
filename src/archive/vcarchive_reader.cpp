#include "vcarchive_reader.hpp"
#include "hashtoname.hpp"
#include <mco/io/file_stream.hpp>
#include <mco/io/stream_utils.hpp>
#include <cstdio>

bool VCArchiveReader::init(const HashNameTable& table) {
	this->table = &table;

	// Read the archive header.
	if(auto n = archiveStream.read(&header, sizeof(header)) != sizeof(header))
		return false;

	// Allocate and read the TOC.
	toc.resize(header.fileCount);
	if(auto n = archiveStream.read(toc.data(), header.fileCount * sizeof(VCArchiveTocEntry)) != header.fileCount * sizeof(VCArchiveTocEntry))
		return false;
	return true;
}

const std::vector<VCArchiveTocEntry>& VCArchiveReader::getToc() const {
	return toc;
}

std::string VCArchiveReader::getFilenameForEnt(const VCArchiveTocEntry& ent) {
	// Look up the hash name table first. If it's there then just return that
	if(auto pathView = hashFindName(ent.hash, *table); pathView) {
		return std::string(*pathView);
	}

	// note the -1 missing is not a bug, but because we need the null terminator
	char fmt[sizeof("unnamed/unknown_ffffffff.bin")] {};
	sprintf(&fmt[0], "unnamed/unknown_%08x.bin", ent.hash);
	return fmt;
}

/// Returns a path for an entry.
std::filesystem::path VCArchiveReader::getPathForEnt(const VCArchiveTocEntry& ent) {
	auto dumpRoot = std::filesystem::current_path() / "dump";
	return dumpRoot / getFilenameForEnt(ent);
}

void VCArchiveReader::dumpFile(const VCArchiveTocEntry& ent) {
	auto path = getPathForEnt(ent);
	if(!std::filesystem::exists(path.parent_path()))
		std::filesystem::create_directories(path.parent_path());

	archiveStream.seek(ent.offset(), mco::Stream::Begin);

	auto fsOut = mco::FileStream::open(path.string().c_str(), mco::FileStream::ReadWrite |mco::FileStream::Create);
	mco::teeStreams(archiveStream, fsOut, ent.size);
	printf("Dumped to \"%s\"\n", path.string().c_str());
}
