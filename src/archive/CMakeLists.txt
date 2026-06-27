add_library(vcarchive_lib
    # shared files
    hashtoname.cpp

    # TODO: probably a shared reader class which inners last/nextgen reader.

    # lastgen-specific files
    lastgen/nhl2k8_hashtoname.cpp # FIXME/TODO may be nice to move this into a game specific library
    lastgen/reader.cpp

)

vc_target(vcarchive_lib)
target_link_libraries(vcarchive_lib PUBLIC
    mco::base
    mco::io
    vc::core
)
add_library(vc::archive ALIAS vcarchive_lib)
