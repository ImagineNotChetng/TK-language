cmake_minimum_required(VERSION 3.20)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project(tklc
    VERSION 1.0
    LANGUAGES CXX
)

add_executable(tklc
    # safetifier | compiler/tkc_static_analysis/safetifier/
    compiler/tkc_static_analysis/safetifier/analyses/uaf/uaf.cpp
    compiler/tkc_static_analysis/safetifier/CFG/analysis/cfg.cpp
    compiler/tkc_static_analysis/safetifier/CFG/analysis/dataflow/dataflow.cxx
    compiler/tkc_static_analysis/safetifier/CFG/analysis/dataflow/dataflowstate.cxx
    compiler/tkc_static_analysis/safetifier/CFG/analysis/dataflow/transferFunctions.cxx
    compiler/tkc_static_analysis/safetifier/CFG/analysis/dataflow/solver/solver.cxx
    compiler/tkc_static_analysis/safetifier/CFG/errors/throwError.cpp
    compiler/tkc_static_analysis/safetifier/state/allocation.cxx
    compiler/tkc_static_analysis/safetifier/state/pointer.cpp
    compiler/tkc_static_analysis/safetifier/state/memory_state_merging.cpp

    # semantic | compiler/tkc_static_analysis/semantic/
    compiler/tkc_static_analysis/semantic/analyzer/analyzer.cxx
    compiler/tkc_static_analysis/semantic/symbol/symbol.cxx
    compiler/tkc_static_analysis/semantic/symboltable/smb.cxx
    compiler/tkc_static_analysis/semantic/Type/type.cxx

    # file and get source | compiler/tkc_frontend/common/
    compiler/tkc_frontend/common/file/file.cxx
    compiler/tkc_frontend/common/getSource/source_loader.cxx

    # lexer | compiler/tkc_frontend/lexer/
    compiler/tkc_frontend/lexer/lexer.cxx

    # parser | compiler/tkc_frontend/parser/
    compiler/tkc_frontend/parser/memory.cxx
    compiler/tkc_frontend/parser/parser.cxx

    # IR | compiler/tkc_ir_middleend/ir/
    compiler/tkc_ir_middleend/ir/ir.cxx
    compiler/tkc_ir_middleend/ir/allocfree.cxx
)

target_include_directories(tklc PUBLIC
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

