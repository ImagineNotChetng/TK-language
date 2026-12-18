add_library(tkc_ir STATIC
ir/ir.cxx
ir/alloc_free.cxx
)

target_include_directories(
${CMAKE_CURRENT_SOURCE_DIR}/
)