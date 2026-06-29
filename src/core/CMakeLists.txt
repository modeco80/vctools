add_library(vccore_lib
    hashtoname.cpp
    vc_iff.cpp
)

vc_target(vccore_lib)
target_link_libraries(vccore_lib PUBLIC
    mco::base
    mco::io
)
add_library(vc::core ALIAS vccore_lib)
