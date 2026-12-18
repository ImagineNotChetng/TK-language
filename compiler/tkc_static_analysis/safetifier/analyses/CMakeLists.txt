add_library(tkc_sftr_uaf_analysis STATIC
uaf/uaf.cpp
)

target_include_directories(
tkc_sftr_uaf_analysis
PUBLIC
tkc_includes
)