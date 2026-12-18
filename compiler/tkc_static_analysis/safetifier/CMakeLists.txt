add_library(tkc_safetifier STATIC
cfg/analysis/cfg.cpp
)

add_subdirectory(state)
add_subdirectory(cfg)
add_subdirectory(analyses)

target_link_libraries(
tkc_safetifier 
PUBLIC
tkc_includes
)

