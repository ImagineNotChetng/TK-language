
add_library(tkc_sftr_state STATIC
src/allocation.cxx
src/memory_state_merging.cpp
src/pointer.cxx
)

target_include_directories(
tkc_sftr_state 
PUBLIC
tkc_includes
)