
add_library(tkc_sftr_state STATIC
src/allocation.cxx
src/memory_state_merging.cpp
src/pointer.cpp
)

target_link_libraries(
tkc_sftr_state 
PUBLIC
tkc_includes
)