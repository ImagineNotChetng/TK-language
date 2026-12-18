cmake_minimum_required(VERSION 3.20)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project(tkc
    VERSION 1.0
    LANGUAGES CXX
)

add_library(tkc_includes INTERFACE)

add_subdirectory(compiler/tkc_frontend/lexer)
add_subdirectory(compiler/tkc_frontend/parser)
add_subdirectory(compiler/tkc_ir_middleend)
add_subdirectory(compiler/tkc_static_analysis/semantic)
add_subdirectory(compiler/tkc_static_analysis/safetifier)
add_subdirectory(compiler/tkc_frontend/common/)




target_include_directories(tkc_includes INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_frontend/lexer
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_static_analysis/semantic
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_frontend/common
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_frontend/common/file
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_frontend/common/getSource
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_frontend/parser
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_ir_middleend/ir
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_static_analysis/safetifier
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_frontend/ast
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_static_analysis
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_frontend
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_ir_middleend
)



target_include_directories(tkc PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_frontend/lexer
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_static_analysis/semantic
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_frontend/common
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_frontend/common/file
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_frontend/common/getSource
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_frontend/parser
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_ir_middleend/ir
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_static_analysis/safetifier
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_frontend/ast
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_static_analysis
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_frontend
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_ir_middleend
)



include(CTest)

if(BUILD_TESTING)

    add_executable(lexer_test
        tests/test_lexer.cxx
        compiler/tkc_frontend/lexer/lexer.cxx
        compiler/tkc_frontend/common/file/file.cxx
    )

    add_test(
        NAME lexer_test
        COMMAND lexer_test
    )


    target_include_directories(lexer_test PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_frontend/common/file
        ${CMAKE_CURRENT_SOURCE_DIR}/compiler/tkc_frontend/lexer
    )


endif()

