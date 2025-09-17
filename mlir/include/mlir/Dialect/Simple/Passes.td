#ifdef MLIR_SIMPLE_PASSES
#define MLIR_SIMPLE_PASSES

include "mlir/Pass/PassBase.td"

def LowerSimpleToArith : Pass<"lower-simple-to-arith"> {
  let summary = "Lower Simple dialect to Arith dialect";
  let description = [{
    This pass converts operations in the Simple dialect to equivalent operations
    in the Arith dialect.
  }];
  let dependentDialects = ["mlir::arith::ArithDialect"];
}

#endif // MLIR_SIMPLE_PASSES