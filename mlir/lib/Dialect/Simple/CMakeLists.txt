# 设置 TableGen 文件路径
set(LLVM_TARGET_DEFINITIONS SimpleOps.td)

# 生成 TableGen 文件
mlir_tablegen(SimpleOps.h.inc -gen-op-decls)
mlir_tablegen(SimpleOps.cpp.inc -gen-op-defs)
mlir_tablegen(SimpleOpsDialect.h.inc -gen-dialect-decls)
mlir_tablegen(SimpleOpsDialect.cpp.inc -gen-dialect-defs)

# 添加包含目录
include_directories(${CMAKE_CURRENT_BINARY_DIR})

# 创建 Dialect 库
add_mlir_library(MLIRSimple
  SimpleDialect.cpp
  LowerSimpleToArithPass.cpp

  LINK_LIBS PUBLIC
  MLIRIR
)