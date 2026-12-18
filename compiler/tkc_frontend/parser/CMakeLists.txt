add_library(tkc_parser STATIC 
src/memory.cxx
src/parser.cxx
)

target_include_directories(tkc_parser PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/
)