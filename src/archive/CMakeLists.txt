add_library(vcarchive_lib
    hashtoname.cpp

    # ps2-specific files
    ps2/nhl2k8_hashtoname.cpp
    ps2/reader.cpp
)

vc_target(vcarchive_lib)
target_link_libraries(vcarchive_lib PUBLIC
    mco::base
    mco::io
    vc::core
)
add_library(vc::archive ALIAS vcarchive_lib)
