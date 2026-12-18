add_library(tkc_semantic STATIC 
analyzer/analyzer.cxx
type/type.cxx
symbol/symbol.cxx
symboltable/smb.cxx
)

target_link_libraries(
tkc_semantic
PUBLIC
tkc_includes
)
