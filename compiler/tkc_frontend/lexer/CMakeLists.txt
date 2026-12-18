add_library(tkc_lexer STATIC
src/lexer.cxx
)

target_include_directories(tkc_lexer PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/
)