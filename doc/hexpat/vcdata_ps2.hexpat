struct Unk {
    u32 fileCount;
    u32 unk2;
    u32 subarchiveCount;
    u32 splitSize; // alignment
    u32 unk5; // alo?
    u32 unk6; // also???
    
    u32 unk7;
    
    // alignment probably
    padding[0x80];
};

struct TocEnt {
    u32 hash; // probabl;y
    u32 size;
    u32 lba;
};

Unk header @ 0;
TocEnt toc[header.fileCount] @ $;