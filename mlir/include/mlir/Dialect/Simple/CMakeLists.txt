set(LLVM_TARGET_DEFINITIONS SimpleOps.td)
mlir_tablegen(SimpleOps.h.inc -gen-op-decls)
mlir_tablegen(SimpleOps.cpp.inc -gen-op-defs)
mlir_tablegen(SimpleOpsDialect.h.inc -gen-dialect-decls)
mlir_tablegen(SimpleOpsDialect.cpp.inc -gen-dialect-defs)

add_public_tablegen_target(MLIRSimpleOpsIncGen)

add_mlir_dialect(SimpleOps simple)