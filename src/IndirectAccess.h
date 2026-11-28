#pragma once
#include "llvm/ADT/SmallVector.h"
#include "llvm/Analysis/LoopInfo.h"
#include "llvm/Analysis/ScalarEvolution.h"
#include "llvm/IR/Instructions.h"

// All indirect loads in loop L whose index array is read in a steady order.
llvm::SmallVector<llvm::LoadInst *, 4>
findIndirectLoads(llvm::Loop *L, llvm::ScalarEvolution &SE);