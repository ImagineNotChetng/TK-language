add_library(tkc_semantic STATIC 
analyzer/analyzer.cxx
type/type.cxx
symbol/symbol.cxx
symboltable/smb.cxx
)

target_include_directories(
tkc_safetifier 
PUBLIC
tkc_includes
)
