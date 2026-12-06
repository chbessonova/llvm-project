// REQUIRES: x86-registered-target, aarch64-registered-target
//
// MCCAS does not support COFF yet: isSupportedTarget() admits it only with the
// hidden -mccas-experimental-coff option. lit.local.cfg sets
// LLVM_TEST_CAS_BACKEND=1 for this directory, which routes every supported
// target through MCCAS, so COFF must still go through the native writer here.
//
// RUN: llvm-mc -triple x86_64-pc-windows-msvc -filetype=obj %s -o %t.x64.obj
// RUN: llvm-readobj --file-headers %t.x64.obj | FileCheck %s --check-prefix=X64
// RUN: llvm-mc -triple aarch64-pc-windows-msvc -filetype=obj %s -o %t.a64.obj
// RUN: llvm-readobj --file-headers %t.a64.obj | FileCheck %s --check-prefix=A64
//
// The option exists (a typo would make llvm-mc reject the command line).
// RUN: llvm-mc -mccas-experimental-coff=false -triple x86_64-pc-windows-msvc \
// RUN:   -filetype=obj %s -o %t.off.obj
// RUN: cmp %t.x64.obj %t.off.obj
//
// X64: Format: COFF-x86-64
// A64: Format: COFF-ARM64

	.text
	.globl	f
f:
	nop
