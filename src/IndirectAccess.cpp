#include "IndirectAccess.h"
#include "llvm/Analysis/ScalarEvolutionExpressions.h"

using namespace llvm;

// If Load's address comes from another load in L (the card-read) return it
static LoadInst *getIndexLoad(LoadInst *Load, Loop *L) {
  auto *GEP = dyn_cast<GetElementPtrInst>(Load->getPointerOperand());

  if (GEP == nullptr)
    return nullptr;

  for (Value *Idx : GEP->indices()) {
    if (auto *Cast = dyn_cast<CastInst>(Idx))
      Idx = Cast->getOperand(0);

    auto *Inner = dyn_cast<LoadInst>(Idx);
    if (Inner != nullptr && L->contains(Inner))
      return Inner;
  }

  return nullptr;
}

// Is the card-read's address a steady march through memory in loop L?
static bool isPredictable(LoadInst *Inner, Loop *L, ScalarEvolution &SE) {
  const SCEV *Addr = SE.getSCEV(Inner->getPointerOperand());

  auto *AR = dyn_cast<SCEVAddRecExpr>(Addr);
  return AR != nullptr

      && AR->getLoop() == L  

      && AR->isAffine()   

      && isa<SCEVConstant>(AR->getStepRecurrence(SE)); 
}

SmallVector<LoadInst *, 4> findIndirectLoads(Loop *L, ScalarEvolution &SE) {
  SmallVector<LoadInst *, 4> Found;

  for (BasicBlock *BB : L->blocks())

    for (Instruction &I : *BB)

      if (auto *Load = dyn_cast<LoadInst>(&I))

        if (LoadInst *Inner = getIndexLoad(Load, L))

          if (isPredictable(Inner, L, SE))

            Found.push_back(Load);

  return Found;
}