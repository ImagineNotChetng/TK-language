add_library(tkc_ir STATIC
ir/ir.cxx
ir/alloc_free.cxx
)

target_link_libraries(
tkc_ir
PUBLIC
tkc_includes
)


