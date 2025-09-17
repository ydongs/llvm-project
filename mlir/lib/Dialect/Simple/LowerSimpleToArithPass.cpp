#include "mlir/Dialect/Simple/SimpleDialect.h"
#include "mlir/Dialect/Arith/IR/Arith.h"
#include "mlir/Pass/Pass.h"
#include "mlir/Transforms/DialectConversion.h"

using namespace mlir;

namespace {
struct LowerSimpleToArithPass
    : public PassWrapper<LowerSimpleToArithPass, OperationPass<>> {
  MLIR_DEFINE_EXPLICIT_INTERNAL_INLINE_TYPE_ID(LowerSimpleToArithPass)
  
  void getDependentDialects(DialectRegistry &registry) const override {
    registry.insert<arith::ArithDialect>();
  }
  
  StringRef getArgument() const final { return "lower-simple-to-arith"; }
  StringRef getDescription() const final {
    return "Lower Simple dialect to Arith dialect";
  }

  void runOnOperation() final;
};
} // namespace

void LowerSimpleToArithPass::runOnOperation() {
  ConversionTarget target(getContext());
  target.addLegalDialect<arith::ArithDialect>();
  target.addIllegalDialect<SimpleDialect>();

  RewritePatternSet patterns(&getContext());
  
  // 转换模式：将 simple.mul_add 转换为 arith.muli + arith.addi
  patterns.add([](MulAddOp op, PatternRewriter &rewriter) {
    Value a = op.getA();
    Value b = op.getB();
    Value c = op.getC();

    Location loc = op.getLoc();
    Value mul = rewriter.create<arith::MulIOp>(loc, a, b);
    Value add = rewriter.create<arith::AddIOp>(loc, mul, c);
    
    rewriter.replaceOp(op, add);
  });

  if (failed(applyPartialConversion(getOperation(), target, std::move(patterns))))
    signalPassFailure();
}

// 注册 Pass
void registerLowerSimpleToArithPass() {
  PassRegistration<LowerSimpleToArithPass>();
}