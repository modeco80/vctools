add_library(vcarchive_lib
    hashtoname.cpp
    nhl2k8_hashtoname.cpp
    vcarchive_reader.cpp
)

vc_target(vcarchive_lib)
target_link_libraries(vcarchive_lib PUBLIC
    mco::base
    mco::io
)
add_library(vc::archive ALIAS vcarchive_lib)
