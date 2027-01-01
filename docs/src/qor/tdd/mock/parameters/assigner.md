# parameters/assigner.h contract

The compile-time walk behind `assignInOut`: visits tuple positions in order and applies the
single-position assignment rule to each; the terminal specialisation stops at the limit.

Used by comparabletuple.md to propagate in/out wrapper values between the configured
arguments and the actual call arguments. The walk is sized by the mocked signature's
parameter count, so it assumes the configured tuple covers every parameter.