// 包含必要的 TableGen 定义
include "mlir/IR/OpBase.td"

// 定义 Simple Dialect
def Simple_Dialect : Dialect {
  let name = "simple";
  let summary = "A simple example dialect";
  let cppNamespace = "::mlir::simple";
}

// 定义 MulAddOp 操作
def MulAddOp : Op<Simple_Dialect, "mul_add"> {
  let summary = "multiply-add operation";
  let description = [{
    The `mul_add` operation computes (a * b) + c.
  }];

  let arguments = (ins AnyType:$a, AnyType:$b, AnyType:$c);
  let results = (outs AnyType:$result);

  let assemblyFormat = "$a $b $c attr-dict `:` type($a) `->` type($result)";
  
  // 简单的构建器
  let builders = [
    OpBuilder<(ins "Value":$a, "Value":$b, "Value":$c)>
  ];
}