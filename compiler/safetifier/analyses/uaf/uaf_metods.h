#pragma once 
#include "safetifier/analyses/uaf/uafState.h"
#include "safetifier/state/memory_state.h"
#include "safetifier/CFG/engine/edge.h"
#include "ir/ir.hxx"

class analyzeUAF {
    private:
    MemoryState& memory;

    UAFResult analyzePointer(
        VariableId id,
        const MemoryState& state
    ) const;

    public:
    explicit analyzeUAF(MemoryState& memory) : memory(memory) {};
    AllocationState getAllocationState(AllocationId id) const;

    bool checkDereference(VariableId id);
    bool checkPointerUse(VariableId id);
    std::optional<AllocationId> resolvePointer(
        VariableId id
    ) const;
    UAFResult analyzeInstruction(
        const IRInstruction& instruction,
         const MemoryState& state) const;
    
    UAFResult analyzeFree(
        VariableId id,
        const MemoryState& state
    ) const;

    UAFResult analyzeCall(
    const IRInstruction& instruction,
    const MemoryState& state
    ) const;

    UAFResult analyzeReturn(
    const IRInstruction& instruction,
    const MemoryState& state
    ) const;
    
};