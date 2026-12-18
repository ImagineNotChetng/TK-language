add_library(tkc_safetifier STATIC)

add_subdirectory(state)
add_subdirectory(cfg)
add_subdirectory(analyses)

target_include_directories(
tkc_safetifier 
PUBLIC
tkc_includes
)

