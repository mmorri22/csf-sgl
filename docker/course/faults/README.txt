Each program here contains ONE deliberate fault. csf-check compiles them to prove
that the tool responsible for catching that fault really does catch it.
blas_test.c has no fault: it checks that OpenBLAS gives correct answers.
ldbl_test.c and x87_test.c have no fault: they check that long double, and on Intel
and AMD the x87 unit, behave as the hardware specifies (Homework 9).

asan_test.c, ubsan_test.c and depth.c are the self-tests from the student13
setup scripts, sanitizer_setup.sh and cobra_setup.sh, without any changes.
