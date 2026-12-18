
add_library(tkc_sftr_cfg STATIC
analysis/cfg.cpp

analysis/dataflow/dataflow.cxx
analysis/dataflow/dataflowstate.cxx
analysis/dataflow/transferFunctions.cxx

analysis/dataflow/solver/solver.cxx
)

target_link_libraries(
tkc_sftr_cfg 
PUBLIC
tkc_includes
)