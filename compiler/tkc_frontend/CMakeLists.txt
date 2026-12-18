add_library(tkc_frontend STATIC)

add_subdirectory(common)
add_subdirectory(lexer)
add_subdirectory(parser)

target_link_libraries(
tkc_frontend
PUBLIC
tkc_includes
)

target_include_directories(tkc_frontend PUBLIC
${CMAKE_CURRENT_SOURCE_DIR}/
)

