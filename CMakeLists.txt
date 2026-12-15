cmake_minimum_required(VERSION 3.20)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project(tklc
    VERSION 1.0
    LANGUAGES CXX
)

add_executable(tklc
# compiler/analysis/

# safetifier | compiler/analysis/safetifier/
compiler/analysis/safetifier/analyses/uaf/uaf.cpp
compiler/analysis/safetifier/CFG/analysis/cfg.cpp
compiler/analysis/safetifier/CFG/analysis/dataflow/dataflow.cxx
compiler/analysis/safetifier/CFG/analysis/dataflow/dataflowstate.cxx
compiler/analysis/safetifier/CFG/analysis/dataflow/transferFunctions.cxx
compiler/analysis/safetifier/CFG/analysis/dataflow/solver/solver.cxx
compiler/analysis/safetifier/CFG/errors/throwError.cpp
compiler/analysis/safetifier/state/allocation.cxx
compiler/analysis/safetifier/state/pointer.cpp
compiler/analysis/safetifier/memory_state_merging.cpp

# semantic | compiler/analysis/semantic/
compiler/analysis/semantic/analyzer/analyzer.cxx
compiler/analysis/semantic/symbol/symbol.cxx
compiler/analysis/semantic/symboltable/smb.cxx
compiler/analysis/semantic/Type/type.cxx

# file and get source | compiler/frontend/common/
compiler/frontend/common/file/file.cxx
compiler/frontend/common/getSource/source_loader.cxx

# lexer | compiler/frontend/lexer/
compiler/frontend/lexer/lexer.cxx

# parser | compiler/frontend/parser/
compiler/frontend/parser/memory.cxx
compiler/frontend/parser/parser.cxx

# IR | compiler/middleend/ir/
compiler/middleend/ir/ir.cxx
compiler/middleend/ir/allocfree.cxx


)

target_include_directories(tklc PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/frontend/lexer
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/analysis/semantic
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/frontend/common
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/frontend/parser
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/middleend/ir
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/analysis/safetifier
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/frontend/ast
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/analysis
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/frontend
    ${CMAKE_CURRENT_SOURCE_DIR}/compiler/middleend
)



include(CTest)

if(BUILD_TESTING)

    add_executable(lexer_test
        tests/test_lexer.cxx
        compiler/frontend/lexer/lexer.cxx
        compiler/frontend/file/file.cxx
    )
    
    add_test(
        NAME lexer_test
        COMMAND lexer_test
    )


    target_include_directories(lexer_test PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/compiler/frontend/file
        ${CMAKE_CURRENT_SOURCE_DIR}/compiler/frontend/lexer
    )

    
endif()