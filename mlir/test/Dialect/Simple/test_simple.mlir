module {
  func.func @test(%arg0: i32, %arg1: i32, %arg2: i32) -> i32 {
    %0 = simple.mul_add(%arg0, %arg1, %arg2) : i32
    func.return %0 : i32
  }
}