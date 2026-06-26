add_executable(vcdata_extract vcdata_extract.cpp)
vc_target(vcdata_extract)
target_link_libraries(vcdata_extract vc::archive)
