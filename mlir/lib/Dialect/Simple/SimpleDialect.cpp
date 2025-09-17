#include "mlir/Dialect/Simple/SimpleDialect.h"

using namespace mlir;
using namespace mlir::simple;

// 使用相对路径包含 Dialect 的实现
#include "SimpleOpsDialect.cpp.inc"

void SimpleDialect::initialize() {
  // 将我们定义的 Operations 添加到 Dialect 中
  addOperations<
#define GET_OP_LIST
#include "SimpleOps.cpp.inc"
  >();
}