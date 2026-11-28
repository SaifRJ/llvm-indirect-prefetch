#include "IndirectAccess.h"

#include "llvm/Config/llvm-config.h"
#include "llvm/IR/PassManager.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Plugins/PassPlugin.h"
#include "llvm/Support/raw_ostream.h"

// Pass orchestration

using namespace llvm;

struct IndirectPrefetchPass : PassInfoMixin<IndirectPrefetchPass> {

  PreservedAnalyses run(Function &F, FunctionAnalysisManager &FAM) {
  
    if (F.isDeclaration())
        return PreservedAnalyses::all();

    LoopInfo &LI = FAM.getResult<LoopAnalysis>(F);
    ScalarEvolution &SE = FAM.getResult<ScalarEvolutionAnalysis>(F);

    for (Loop *L : LI.getLoopsInPreorder()) {
    
        if (!L->isInnermost())
            continue;

        for (LoadInst *Load : findIndirectLoads(L, SE))
            errs() << "INDIRECT in " << F.getName() << ": " << *Load << "\n";
        }

    return PreservedAnalyses::all();
}};

 // opt entry
extern "C" LLVM_ATTRIBUTE_WEAK PassPluginLibraryInfo llvmGetPassPluginInfo() {
    
    return {LLVM_PLUGIN_API_VERSION, "IndirectPrefetch", LLVM_VERSION_STRING,
        [](PassBuilder &PB) {
            PB.registerPipelineParsingCallback(
                [](StringRef Name, FunctionPassManager &FPM,
                
                ArrayRef<PassBuilder::PipelineElement>) {
                    if (Name == "indirect-prefetch") {
                        FPM.addPass(IndirectPrefetchPass());
                        return true;
                    }
                  
                return false;
            });
        }};
};